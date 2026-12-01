#include "Shop.h"

#include <algorithm>  // std::min / std::max

namespace Tower
{
    
    namespace
    {
        // --------------------------------------------------------------------
        // 階層ごとのコスト別出現率（%）
        //   行 = 階層（上から1階層〜10階層）
        //   列 = コスト（左から1コスト〜5コスト）
        //   各行の合計は必ず100にすること
        //   例）5階層では 1コスト45% / 2コスト33% / 3コスト20% / 4コスト2%
        // --------------------------------------------------------------------
        const int ShopOdds[MaxFloor][CostTierCount] =
        {
            //   1     2   3   4   5 コスト
                { 100,  0,  0,  0,  0 }, // 1階層
                { 100,  0,  0,  0,  0 }, // 2階層
                {  75, 25,  0,  0,  0 }, // 3階層
                {  55, 30, 15,  0,  0 }, // 4階層
                {  45, 33, 20,  2,  0 }, // 5階層
                {  30, 40, 25,  5,  0 }, // 6階層
                {  20, 32, 35, 12,  1 }, // 7階層
                {  15, 22, 35, 25,  3 }, // 8階層
                {  10, 15, 30, 33, 12 }, // 9階層
                {   5, 10, 20, 40, 25 }, // 10階層
        };

        // コストごとの、1キャラあたりの在庫数
        //   [0] = 1コスト … [4] = 5コスト。高コストほど少ない
        const int UnitCopies[CostTierCount] = { 30, 25, 18, 12, 9 };

        // コストが1〜5の範囲内か
        bool IsValidCost(int cost)
        {
            return cost >= 1 && cost <= CostTierCount;
        }

        // 階層を1〜10の範囲に収める（0以下なら1、11以上なら10）
        int ClampFloor(int floor)
        {
            return std::max(1, std::min(floor, MaxFloor));
        }
    }

    // ========================================================================
    // UnitPool（在庫）
    // ========================================================================

    // コストごとの最初の在庫数を返す
    int UnitPool::CopiesPerUnit(int cost)
    {
        // 配列は0始まりなので、コスト1 → [0] になるよう 1 を引く
        return IsValidCost(cost) ? UnitCopies[cost - 1] : 0;
    }

    // キャラを在庫に登録する
    bool UnitPool::RegisterUnit(UnitId id, int cost)
    {
        // 不正なIDやコストは登録しない
        if (id == NoUnit || !IsValidCost(cost)) return false;

        // 同じIDの二重登録はしない
        if (m_entries.count(id) != 0) return false;

        // 在庫数はコストで決まる。最初は「今の在庫数 = 最大在庫数」
        const int copies = CopiesPerUnit(cost);
        m_entries.emplace(id, Entry{ cost, copies, copies });

        // コストごとの一覧にも追加しておく（抽選のときに使う）
        m_tiers[cost - 1].push_back(id);
        return true;
    }

    // キャラのコストを返す
    int UnitPool::GetCost(UnitId id) const
    {
        auto it = m_entries.find(id);
        return it != m_entries.end() ? it->second.cost : 0;  // 見つからなければ0
    }

    // キャラの残り在庫数を返す
    int UnitPool::GetRemaining(UnitId id) const
    {
        auto it = m_entries.find(id);
        return it != m_entries.end() ? it->second.remaining : 0;  // 見つからなければ0
    }

    // 指定コストのキャラ全員分の残り在庫を合計する
    int UnitPool::GetRemainingInTier(int cost) const
    {
        if (!IsValidCost(cost)) return 0;

        int total = 0;
        for (UnitId id : m_tiers[cost - 1])
        {
            total += m_entries.at(id).remaining;
        }
        return total;
    }

    // 在庫から取り出す
    bool UnitPool::Take(UnitId id, int count)
    {
        auto it = m_entries.find(id);
        if (it == m_entries.end() || count <= 0) return false;  // 未登録・不正な数

        if (it->second.remaining < count) return false;         // 在庫が足りない

        it->second.remaining -= count;
        return true;
    }

    // 在庫に戻す
    void UnitPool::Return(UnitId id, int count)
    {
        auto it = m_entries.find(id);
        if (it == m_entries.end() || count <= 0) return;  // 未登録・不正な数は無視

        // 最初の在庫数を超えないようにする（バグで増えすぎるのを防ぐ）
        Entry& e = it->second;
        e.remaining = std::min(e.remaining + count, e.maxCopies);
    }

    // 指定コストのキャラを、残り在庫の数に比例した確率で1体選ぶ
    //
    // 【しくみ】在庫を1列に並べて、その中から1つをくじ引きするイメージ
    //   例）キャラA:在庫3、キャラB:在庫1 のとき
    //       [A][A][A][B] の4つから1つ選ぶ → Aは3/4、Bは1/4 の確率
    UnitId UnitPool::Pick(int cost, std::mt19937& rng) const
    {
        // そのコストの在庫が1体もなければ選べない
        const int total = GetRemainingInTier(cost);
        if (total <= 0) return NoUnit;

        // 0 〜 (合計-1) の中からランダムに1つ選ぶ
        std::uniform_int_distribution<int> dist(0, total - 1);
        int roll = dist(rng);

        // 先頭のキャラから順に「在庫数ぶんの幅」を引いていき、
        // roll がその幅に収まったキャラを当たりにする
        for (UnitId id : m_tiers[cost - 1])
        {
            const int remaining = m_entries.at(id).remaining;
            if (roll < remaining) return id;
            roll -= remaining;
        }
        return NoUnit;  // 計算上ここには来ない（念のため）
    }

    // ========================================================================
    // Shop（階層間ショップ）
    // ========================================================================

    // コンストラクタ：在庫を覚え、乱数を初期化し、5枠を空にする
    Shop::Shop(UnitPool& pool, std::uint32_t seed)
        : m_pool(pool)
        , m_rng(seed)
    {
        m_slots.fill(NoUnit);
    }

    // デストラクタ：並んだままのキャラを在庫に戻す
    Shop::~Shop()
    {
        ReturnSlotsToPool();
    }

    // ショップを開く
    void Shop::Open(int clearedFloor)
    {
        // これから挑む階層（クリアした階層 + 1）の出現率に切り替える
        // 最上階（10階層）より上にはならないよう丸める
        m_oddsFloor = ClampFloor(clearedFloor + 1);

        // ロック中なら前回の並びをそのまま残す
        if (m_locked) return;

        // 無料で5枠を入れ替える
        Refresh();
    }

    // リロール
    ShopResult Shop::Reroll(int& gold)
    {
        // お金が足りなければ何もしない
        if (gold < RerollCost) return ShopResult::NotEnoughGold;

        // 費用を払って5枠を入れ替える
        gold -= RerollCost;
        Refresh();
        return ShopResult::Success;
    }

    // 購入
    ShopResult Shop::Buy(int slot, int& gold, const CanReceiveFunc& canReceive, UnitId* outUnit)
    {
        // 1. 枠番号のチェック（0〜4のみ）
        if (slot < 0 || slot >= ShopSlotCount) return ShopResult::InvalidSlot;

        // 2. 枠が空（購入済み・在庫切れ）でないか
        const UnitId id = m_slots[slot];
        if (id == NoUnit) return ShopResult::EmptySlot;

        // 3. お金が足りるか（値段 = コスト）
        const int cost = m_pool.GetCost(id);
        if (gold < cost) return ShopResult::NotEnoughGold;

        // 4. チームが受け取れるか（判定関数が渡されているときだけ確認）
        if (canReceive && !canReceive(id)) return ShopResult::CannotReceive;

        // 5. 支払って、枠を空にする
        //    在庫はショップに並べた時点で取り出し済みなので、ここでは減らさない
        gold -= cost;
        m_slots[slot] = NoUnit;

        // 6. 買ったキャラIDを呼び出し側に返す
        if (outUnit) *outUnit = id;
        return ShopResult::Success;
    }

    // 売却
    int Shop::Sell(UnitId id, int star, int& gold)
    {
        // 未登録のキャラ、または星が1〜3以外なら売れない
        const int cost = m_pool.GetCost(id);
        const int copies = GetCopiesForStar(star);
        if (cost == 0 || copies == 0) return 0;

        // 売却額を所持金に足す
        const int price = GetSellPrice(cost, star);
        gold += price;

        // 合成に使った体数を在庫に戻す（★2なら3体、★3なら9体）
        m_pool.Return(id, copies);
        return price;
    }

    // 並んでいるキャラをすべて在庫に戻す
    void Shop::ReleaseAll()
    {
        ReturnSlotsToPool();
    }

    // 指定した階層の出現率を返す
    std::array<int, CostTierCount> Shop::GetOdds(int floor)
    {
        const int f = ClampFloor(floor);  // 1〜10に収める

        // 出現率表から、その階層の行をコピーして返す（配列は0始まりなので f - 1）
        std::array<int, CostTierCount> odds{};
        for (int i = 0; i < CostTierCount; ++i)
        {
            odds[i] = ShopOdds[f - 1][i];
        }
        return odds;
    }

    // その星を作るのに使う★1の数
    int Shop::GetCopiesForStar(int star)
    {
        switch (star)
        {
        case 1: return 1;  // ★1 = 1体
        case 2: return 3;  // ★2 = ★1を3体合成
        case 3: return 9;  // ★3 = ★2を3体合成 = ★1が9体分
        default: return 0; // それ以外は不正
        }
    }

    // 売却額を計算する
    int Shop::GetSellPrice(int cost, int star)
    {
        const int copies = GetCopiesForStar(star);
        if (!IsValidCost(cost) || copies == 0) return 0;

        // 合成に使った合計額（例: 3コストの★2 → 3G × 3体 = 9G）
        const int total = cost * copies;

        // ★1、または1コストのキャラは合計額をそのまま返す
        if (star == 1 || cost == 1) return total;

        // ★2以上は合計額から1G引く（例: 3コストの★2 → 9G - 1 = 8G）
        return total - 1;
    }

    // 5枠を入れ替える
    void Shop::Refresh()
    {
        // 並んでいた（買われなかった）キャラを先に在庫へ戻す
        ReturnSlotsToPool();

        // 5枠それぞれにキャラを1体ずつ並べる
        for (UnitId& slot : m_slots)
        {
            // 1. 出現率に従ってコストを決める
            const int tier = RollCostTier();

            // 2. そのコストのキャラを在庫から1体選んで取り出す
            //    そのコストの在庫が0なら、1つ下のコストで選び直す
            //    （例: 5コストが品切れ → 4コストから選ぶ）
            for (int cost = tier; cost >= 1; --cost)
            {
                const UnitId id = m_pool.Pick(cost, m_rng);
                if (id != NoUnit && m_pool.Take(id))
                {
                    slot = id;
                    break;
                }
            }
            // 1コストまで全部品切れなら、その枠は空（NoUnit）のまま
        }
    }

    // 並んでいるキャラを在庫に戻し、枠を空にする
    void Shop::ReturnSlotsToPool()
    {
        for (UnitId& slot : m_slots)
        {
            if (slot != NoUnit)
            {
                m_pool.Return(slot);
                slot = NoUnit;
            }
        }
    }

    // 出現率に従ってコスト（1〜5）を1つ決める
    //
    // 【しくみ】1〜100の数をランダムに選び、出現率を順に引いていく
    //   例）出現率が 75% / 25% / 0% / 0% / 0% のとき
    //       roll = 80 → 80-75=5（まだ残る）→ 5-25=-20（0以下になった）→ 2コスト
    //       roll = 30 → 30-75=-45（0以下になった）→ 1コスト
    int Shop::RollCostTier()
    {
        const int f = m_oddsFloor;  // Open で決めた階層を使う

        std::uniform_int_distribution<int> dist(1, 100);
        int roll = dist(m_rng);

        for (int i = 0; i < CostTierCount; ++i)
        {
            roll -= ShopOdds[f - 1][i];
            if (roll <= 0) return i + 1;  // i は0始まりなので +1 してコストにする
        }
        return 1;  // 表の合計が100未満だった場合の保険（1コストにする）
    }
}
