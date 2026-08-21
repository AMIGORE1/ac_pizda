#pragma once
#include "../../../ext/imgui/imgui.h"
#include "../../sdk/glob/offsets.h"
#include "../../sdk/glob/struct.h"
#include "../../sdk/glob/config.h"
#include "../../sdk/math/math.h"
#include "../../sdk/mem/mem.h"
#include "visual.h"

namespace aim
{
    inline Vector3 NearEnemy = { 0,0,0 };
    inline bool HasTarget    = false;

    void Update();
    Entity* GetClosestEnemy(Vector2& outTargetScreenPos);
    Entity* GetClosestEnemy();
    Vector3 GetClosestEnemyV();

    void SilentAim();
    void AimBot(Entity* target, Entity* localPlayer);
    void FOVCircle(float radius, bool hasTarget, const Vector2& targetPos, ImU32 color, float thickness = 1.5f, int segments = 64);
    void WeaponStats(Entity* localPlayer);
}