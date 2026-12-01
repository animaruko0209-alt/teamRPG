#include "PlayerData.h"

#include <algorithm>
#include <random>
#include <unordered_map>

PlayerData::PlayerData(const std::string& name, int maxHp, int maxMp, int attack,
    int defense, int speed, int critRate, double critMultiplier)
    : mName(name)
    , mMaxHp(maxHp)
    , mMaxMp(maxMp)
    , mHp(maxHp)
    , mMp(maxMp)
    , mAttack(attack)
    , mDefense(defense)
    , mSpeed(speed)
    , mCritRate(critRate)
    , mCritMultiplier(critMultiplier)
{
}

PlayerData::AttackResult PlayerData::CalcAttackDamage(int targetDefense) const
{
    int damage = std::max(0, mAttack - targetDefense);

    // クリティカル抽選（0～99 の乱数がクリティカル率未満なら当たり）。
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> roll(0, 99);
    const bool critical = roll(rng) < mCritRate;

    if (critical)
    {
        damage = static_cast<int>(damage * mCritMultiplier);
    }
    return { damage, critical };
}

const std::vector<Skill>& PlayerData::GetSkillList() const
{
    return GetSkills(mName);
}

bool PlayerData::UseSkill(size_t skillIndex, int targetDefense, AttackResult& result)
{
    const auto& skills = GetSkillList();
    if (skillIndex >= skills.size()) return false;

    const Skill& skill = skills[skillIndex];
    if (!UseMp(skill.mpCost)) return false; // MPが足りなければ使えない

    int damage = std::max(0, static_cast<int>(mAttack * skill.powerRate) - targetDefense);

    // 通常攻撃と同じクリティカル判定。
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> roll(0, 99);
    const bool critical = roll(rng) < mCritRate;
    if (critical)
    {
        damage = static_cast<int>(damage * mCritMultiplier);
    }

    result = { damage, critical };
    return true;
}

void PlayerData::TakeDamage(int amount)
{
    mHp -= amount;
    if (mHp < 0) mHp = 0;
}

int PlayerData::HealHp(int amount)
{
    const int before = mHp;
    mHp = std::min(mMaxHp, mHp + amount);
    return mHp - before;
}

int PlayerData::HealMp(int amount)
{
    const int before = mMp;
    mMp = std::min(mMaxMp, mMp + amount);
    return mMp - before;
}

bool PlayerData::UseMp(int amount)
{
    if (mMp < amount) return false;
    mMp -= amount;
    return true;
}

int GetTeamLimit(int floor)
{
    // 1階層目＝2人、そこから1階層ごとに+1、最大4人。
    return std::min(4, std::max(1, floor) + 1);
}

bool PartyData::AddMember(std::shared_ptr<PlayerData> member, int floor)
{
    if (!member) return false;
    if (static_cast<int>(mMembers.size()) >= GetTeamLimit(floor)) return false;
    mMembers.push_back(member);
    return true;
}

void PartyData::AddMoney(int amount)
{
    mMoney += amount;
    if (mMoney < 0) mMoney = 0;
}

bool PartyData::SpendMoney(int amount)
{
    if (mMoney < amount) return false;
    mMoney -= amount;
    return true;
}

// キャラごとの初期ステータス表。
// 並びは 最大HP・最大MP・攻撃力・防御力・スピード・クリティカル率(％)・クリティカル倍率 の順。
// ※数値はすべて仮の値。バランスを見て調整すること。
namespace
{
    struct PlayerStats
    {
        int maxHp;
        int maxMp;
        int attack;
        int defense;
        int speed;
        int critRate;
        double critMultiplier;
    };

    const std::unordered_map<std::string, PlayerStats>& GetPlayerTable()
    {
        static const std::unordered_map<std::string, PlayerStats> table = {
            { "初号機",     { 120, 30, 22, 8,  8, 10, 1.5 } },
            { "零号機",     { 140, 20, 18, 12, 6, 5,  1.5 } },
            { "二号機",     { 110, 30, 25, 6,  10, 15, 1.5 } },
            { "三号機",     { 115, 25, 21, 8,  9, 10, 1.5 } },
            { "4号機",      { 105, 35, 20, 7,  11, 10, 1.5 } },
            { "仮設5号機",  { 130, 20, 20, 10, 7, 10, 1.5 } },
            { "Mark.06",    { 125, 40, 23, 9,  9, 10, 1.5 } },
            { "8号機",      { 100, 30, 19, 6,  13, 20, 1.5 } },
            { "カヲル",     { 90,  50, 24, 5,  12, 15, 1.5 } },
            { "Default",    { 100, 30, 20, 5,  10, 10, 1.5 } },
        };
        return table;
    }
} // namespace

std::shared_ptr<PlayerData> CreatePlayer(const std::string& name)
{
    const auto& table = GetPlayerTable();
    const auto it = table.find(name);
    const PlayerStats& s = (it != table.end()) ? it->second : table.at("Default");
    return std::make_shared<PlayerData>(name, s.maxHp, s.maxMp, s.attack,
        s.defense, s.speed, s.critRate, s.critMultiplier);
}
