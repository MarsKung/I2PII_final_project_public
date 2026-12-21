#ifndef UPGRADECARD_H_INCLUDED
#define UPGRADECARD_H_INCLUDED

#include <memory>
#include <string>
#include <vector>
#include "../characters/Hero.h"

// 升級卡片的抽象類別，每種卡片自己寫 apply 決定效果
class UpgradeCard
{
public:
	UpgradeCard(const std::string &name, const std::string &description) : name(name), description(description) {}
	virtual ~UpgradeCard() {}
	virtual void apply(Hero &hero) const = 0;
	const std::string &get_name() const { return name; }
	const std::string &get_description() const { return description; }
	static std::vector<std::unique_ptr<UpgradeCard>> draw_three(); // 隨機抽三張不一樣的
private:
	std::string name, description;
};

class DamageCard : public UpgradeCard
{
public:
	DamageCard() : UpgradeCard("烈焰增幅", "普攻傷害 +20%") {}
	void apply(Hero &hero) const override { hero.upgrade_damage(0.2); }
};

class SpeedCard : public UpgradeCard
{
public:
	SpeedCard() : UpgradeCard("疾風之靴", "移動速度 +15%") {}
	void apply(Hero &hero) const override { hero.upgrade_speed(0.15); }
};

class ShotCard : public UpgradeCard
{
public:
	ShotCard() : UpgradeCard("散射火種", "普攻多射 2 發") {}
	void apply(Hero &hero) const override { hero.upgrade_shots(2); }
};

class EnergyCard : public UpgradeCard
{
public:
	EnergyCard() : UpgradeCard("能量迴路", "能量回復 +25%") {}
	void apply(Hero &hero) const override { hero.upgrade_energy_regen(0.25); }
};

class HealthCard : public UpgradeCard
{
public:
	HealthCard() : UpgradeCard("鋼鐵之心", "最大生命 +30") {}
	void apply(Hero &hero) const override { hero.upgrade_max_hp(30); }
};

#endif
