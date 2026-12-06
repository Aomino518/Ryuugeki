#include "EnemyManager.h"
#include <format>
#include <fstream>
#include "GameTime.h"
#include "Logger.h"
#include "Player.h"
#include "Enemy.h"

void EnemyManager::Init(const std::shared_ptr<Player>& player) {
	enemies_.clear();
	spawnList_.clear();
	player_ = player;
	boss_ = std::make_unique<Boss>();
	isBossSpawned_ = false;
	dethParticle_.Init();

	if (!LoadSpawnSchedule("resources/json/enemySpawn.json")) {
		Logger::Write(Logger::LogLevel::Error, "敵の出現スケジュールを読み込めませんでした");
	}
}

void EnemyManager::Update() {
	if (!isStopFrame_) {
		elapsedTime_ += Time::GetDeltaTime();
	}

	UpdateBoss();
	UpdateEnemySpawn();
	ChackPlayerCollisions();
	UpdateEnemy();

	auto player = player_.lock();
	if (!player) {
		return;
	}

	auto& bullets = player->GetBullets();
	for (auto& bullet : bullets) {
		if (bullet->GetIsShot()) {
			UpdatePlayerBullet(bullet);
		}
	}

	dethParticle_.Update();
	boss_->Update(player->GetPosition());
}

void EnemyManager::Draw() {
	for (auto& enemy : enemies_) {
		enemy->Draw();
	}
	boss_->Draw();
	dethParticle_.Draw();
}

void EnemyManager::DebugDraw()
{
	for (auto& enemy : enemies_) {
		enemy->DebugDraw();
	}

	boss_->DrawDebug();
}

void EnemyManager::DrawImGui()
{
	boss_->DrawImGui();
}

void EnemyManager::SetIsMoveStop(bool flag)
{
	isStopFrame_ = flag;
	for (auto& enemy : enemies_) {
		enemy->SetIsMoveStop(flag);
	}
}

void EnemyManager::UpdateVisuals()
{
	for (auto& enemy : enemies_) {
		enemy->UpdateVisuals();
	}

	if (boss_) {
		for (auto& bullet : boss_->GetBullets()) {
			bullet->UpdateVisuals();
		}
		boss_->UpdateVisuals();
	}

}

bool EnemyManager::LoadSpawnSchedule(const std::string& filePath)
{
	std::ifstream file(filePath);

	if (!file.is_open()) {
		return false;
	}

	json root;
	file >> root;

	for (const json& enemyJson : root.at("enemies")) {
		EnemySpawnData data{};

		data.spawnTime = enemyJson.at("spawnTime").get<float>();
		const std::string patternName = enemyJson.at("pattern").get<std::string>();
		data.enemyPattern = ConvertEnemyPattern(patternName);
		const json& positionJson = enemyJson.at("position");
		data.position = {
			positionJson.at("x").get<float>(),
			positionJson.at("y").get<float>(),
			positionJson.at("z").get<float>()
		};

		Logger::Write(
			Logger::LogLevel::Debug,
			std::format(
				"敵スケジュール読込: "
				"time={:.3f}, pattern={}, "
				"position=({:.2f}, {:.2f}, {:.2f})",
				data.spawnTime,
				patternName,
				data.position.x,
				data.position.y,
				data.position.z));

		spawnList_.push_back(data);
	}

	return true;
}

EnemyPattern EnemyManager::ConvertEnemyPattern(const std::string& patternName) const
{
	if (patternName == "Straight") {
		return EnemyPattern::Straight;
	}

	if (patternName == "KeepStop") {
		return EnemyPattern::KeepStop;
	}

	throw std::runtime_error("未対応のEnemyPatternです: " + patternName);
}

void EnemyManager::SpawnEnemy(const EnemySpawnData& data)
{
	auto player = player_.lock();
	if (!player) {
		Logger::Write(Logger::LogLevel::Error, "敵生成時にplayerを取得できませんでした");
		return;
	}

	const Vector3 playerPos = player->GetPosition();
	const Vector3 routePos = player->GetScrollPosition();
	const Vector3 spawnPos = {
		routePos.x + data.position.x,
		routePos.y + data.position.y,
		playerPos.z + data.position.z
	};

	Logger::Write(
		Logger::LogLevel::Debug,
		std::format(
			"敵生成: player=({:.2f}, {:.2f}, {:.2f}), "
			"offset=({:.2f}, {:.2f}, {:.2f}), "
			"spawn=({:.2f}, {:.2f}, {:.2f})",
			playerPos.x,
			playerPos.y,
			playerPos.z,
			data.position.x,
			data.position.y,
			data.position.z,
			spawnPos.x,
			spawnPos.y,
			spawnPos.z));

	auto enemy = std::make_unique<Enemy>();
	enemy->Init(data.enemyPattern, spawnPos);
	enemies_.push_back(std::move(enemy));
}

void EnemyManager::UpdatePlayerBullet(std::unique_ptr<Bullet>& bullet)
{
	for (auto it = enemies_.begin(); it != enemies_.end();) {
		Enemy* enemy = it->get();

		if (!enemy->GetIsAlive()) {
			++it;
			continue;
		}

		// 敵に弾が当たったとき
		if (IsCollision(bullet->GetSphere(), enemy->GetSphere())) {
			bullet->SetDebugHit();
			bullet->SetIsShot(false);
			enemy->SetIsDebugHit();
			dethParticle_.SpawnHitEffect(enemy->GetPosition());
			it = enemies_.erase(it);
			break;
		} else {
			it++;
		}

	}

	if (!boss_->GetIsAlive()) {
		return;
	}

	// Bossに弾が当たったとき
	if (IsCollision(bullet->GetSphere(), boss_->GetSphere()) && boss_->GetIsAlive()) {
		bullet->SetDebugHit();
		bullet->SetIsShot(false);
		boss_->Damage();
	}
}

void EnemyManager::UpdateBoss()
{
	auto player = player_.lock();
	if (!isBossSpawned_ && elapsedTime_ >= 55.0f) {
		const Vector3 routePos = player->GetScrollPosition();
		boss_->Init(Vector3{ routePos.x, routePos.y, player->GetPosition().z + 50.0f }, player->GetPosition());
		isBossSpawned_ = true;
	}

	bool isBossAlive = boss_->GetIsAlive();

	if (wasBossAlive_ && !isBossAlive && boss_->GetHp() == 0) {
		dethParticle_.SpawnHitEffect(boss_->GetPosition());
	}

	wasBossAlive_ = isBossAlive;

	// bossを倒したら終了
	if (isBossSpawned_ && !boss_->GetIsAlive()) {
		isFinished_ = true;
	}
}

void EnemyManager::UpdateEnemySpawn()
{
	for (auto it = spawnList_.begin(); it != spawnList_.end();) {
		if (elapsedTime_ >= it->spawnTime) {
			SpawnEnemy(*it);
			it = spawnList_.erase(it);
		} else {
			it++;
		}
	}
}

void EnemyManager::UpdateEnemy()
{
	auto player = player_.lock();
	for (auto it = enemies_.begin(); it != enemies_.end();) {
		(*it)->Update();

		if ((*it)->GetExitFinished() || (*it)->GetPosition().z < player->GetPosition().z - 50.0f) {
			it = enemies_.erase(it);
		} else {
			++it;
		}
	}
}

void EnemyManager::ChackPlayerCollisions()
{
	auto player = player_.lock();
	if (player->GetIsAlive()) {
		for (auto it = enemies_.begin(); it != enemies_.end();) {
			Enemy* enemy = it->get();

			if (!enemy->GetIsAlive()) {
				++it;
				continue;
			}

			auto& enemyBullet = enemy->GetBullet();

			if (enemyBullet->GetIsShot() && IsCollision(player->GetSphere(), enemyBullet->GetSphere())) {
				player->SetIsDebugHit();
				player->Damage();
				enemyBullet->SetIsDebugHit();
				enemyBullet->SetIsShot(false);
			}

			if (enemy->GetIsAlive() && IsCollision(player->GetSphere(), enemy->GetSphere())) {
				player->Damage();
				dethParticle_.SpawnHitEffect(enemy->GetPosition());
				it = enemies_.erase(it);
			} else {
				it++;
			}
		}

		if (boss_->GetIsAlive() &&
			IsCollision(player->GetSphere(), boss_->GetSphere())) {
			player->Damage();
		}

		auto& bossBullets = boss_->GetBullets();

		for (auto& bullet : bossBullets) {
			if (bullet->GetIsShot() && IsCollision(player->GetSphere(), bullet->GetSphere())) {
				player->Damage();
				bullet->SetIsShot(false);
			}
		}
	}
}
