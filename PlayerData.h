#pragma once

#include <string>
#include <vector>
#include <memory>
#include "Skill.h"

// 味方キャラクター1体のデータと戦闘処理を持つクラス。
// 経験値・レベル制はなし。クリティカル倍率はキャラごとに変えられる。
class PlayerData
{
public:
    PlayerData(const std::string& name, int maxHp, int maxMp, int attack,
        int defense, int speed, int critRate, double critMultiplier = 1.5);

    // 基本情報
    const std::string& GetName() const { return mName; }

    // ステータス取得
    int GetMaxHp() const { return mMaxHp; }
    int GetMaxMp() const { return mMaxMp; }
    int GetHp() const { return mHp; }
    int GetMp() const { return mMp; }
    int GetAttack() const { return mAttack; }
    int GetDefense() const { return mDefense; }
    int GetSpeed() const { return mSpeed; }
    int GetCritRate() const { return mCritRate; }              // クリティカル率（％）
    double GetCritMultiplier() const { return mCritMultiplier; } // クリティカル倍率

    bool IsDead() const { return mHp <= 0; }

    // 攻撃結果。ダメージ量と、クリティカルだったかどうかを返す。
    struct AttackResult
    {
        int damage;
        bool critical;
    };

    // 攻撃力を相手の防御力で引いてダメージを計算する。
    // クリティカル率で抽選し、当たればダメージに自分のクリティカル倍率を掛ける。
    AttackResult CalcAttackDamage(int targetDefense) const;

    // このキャラの固有技3つを返す。
    const std::vector<Skill>& GetSkillList() const;

    // 固有技を使う。MPが足りない・番号が範囲外なら false を返し、何もしない。
    // 成功したらMPを消費し、ダメージ結果を result に入れる。
    // ダメージは「攻撃力 × 技の威力倍率 − 相手の防御力」で、クリティカル判定も行う。
    // 対象が全体の技でも、ダメージ計算は1体分ずつこの関数で行う。
    bool UseSkill(size_t skillIndex, int targetDefense, AttackResult& result);

    // 被弾処理。HPは0未満にならない。
    void TakeDamage(int amount);

    // 回復処理。最大値を超えない。戻り値は実際に回復した量。
    int HealHp(int amount);
    int HealMp(int amount);

    // MPを消費する。足りなければ消費せず false を返す。
    bool UseMp(int amount);

private:
    std::string mName;
    int mMaxHp;
    int mMaxMp;
    int mHp;
    int mMp;
    int mAttack;
    int mDefense;
    int mSpeed;
    int mCritRate;          // ％（0～100）
    double mCritMultiplier; // クリティカル時のダメージ倍率
};

// 階層ごとのパーティ上限を返す。
// 1階層目＝2人、2階層目＝3人、3階層目以降＝4人（最大）。
int GetTeamLimit(int floor);

// パーティ全体の状態（メンバーと所持金）を管理する。
// 所持金はショップでの購入・リロールに使う。
class PartyData
{
public:
    // 現在の階層のパーティ上限に達していなければメンバーを追加する。
    bool AddMember(std::shared_ptr<PlayerData> member, int floor);
    const std::vector<std::shared_ptr<PlayerData>>& GetMembers() const { return mMembers; }

    int GetMoney() const { return mMoney; }
    void AddMoney(int amount);
    // 所持金が足りなければ支払わず false を返す。
    bool SpendMoney(int amount);

private:
    std::vector<std::shared_ptr<PlayerData>> mMembers;
    int mMoney = 0;
};

// キャラ名から初期ステータスを取得して PlayerData を生成する。
// 未登録の名前は Default の値で生成する。
std::shared_ptr<PlayerData> CreatePlayer(const std::string& name);
