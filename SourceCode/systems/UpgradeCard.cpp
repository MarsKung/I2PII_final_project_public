#include "UpgradeCard.h"
#include <cstdlib>

std::vector<std::unique_ptr<UpgradeCard>>
UpgradeCard::draw_three() {
	std::vector<std::unique_ptr<UpgradeCard>> cards;
	cards.push_back(std::make_unique<DamageCard>());
	cards.push_back(std::make_unique<SpeedCard>());
	cards.push_back(std::make_unique<ShotCard>());
	cards.push_back(std::make_unique<EnergyCard>());
	cards.push_back(std::make_unique<HealthCard>());
	// 一直隨機丟掉一張，直到剩三張
	while(cards.size() > 3)
		cards.erase(cards.begin() + rand() % cards.size());
	return cards;
}
