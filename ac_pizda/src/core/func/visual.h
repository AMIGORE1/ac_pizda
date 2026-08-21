#pragma once
#include "../../../ext/imgui/imgui.h"
#include "../../sdk/glob/offsets.h"
#include "../../sdk/glob/struct.h"
#include "../../sdk/glob/config.h"
#include "../../sdk/math/math.h"
#include "../../sdk/mem/mem.h"


namespace esp
{
	void RenderESP(Entity* player, Entity* localPlayer, const Matrix4x4& viewMatrix, int screenW, int screenH, ImDrawList* drawList);
	void DrawBox(ImDrawList* drawList, const ImVec2& topLeft, const ImVec2& bottomRight, ImU32 color, float thickness = 1.5f);
	void DrawCornerBox(ImDrawList* drawList, const ImVec2& topLeft, const ImVec2& bottomRight, ImU32 color, float thickness);
	void DrawHeadDot(ImDrawList* drawList, const Vector2& screenHeadPos);
	bool WorldToScreen(Vector3 pos, Vector2& screen, const Matrix4x4& matrix, int windowWidth, int windowHeight);
	void DrawLines(ImDrawList* drawList, const Vector2& screenHead, const Vector2& screenFoot, int screenW, int screenH);
	void DrawHpBar(Entity* player, float boxHeight, ImVec2 topLeft, ImVec2 bottomRight, ImDrawList* drawList);
	void DrawFillBox(const ImVec2& topLeft, const ImVec2& bottomRight, ImDrawList* drawList);
	void Update();
}