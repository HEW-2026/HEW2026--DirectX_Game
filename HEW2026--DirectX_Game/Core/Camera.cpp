#include "Camera.h"
#include "Config.h"
#include "DrawList.h"
#include <math.h>
#include <stdlib.h> // rand

void Camera::Init()
{
	m_pos = { 0.0f, 0.0f };
	m_target = { 0.0f, 0.0f };
	m_shakeOffset = { 0.0f, 0.0f };
	m_viewScale = 1.0f;
	m_viewScaleTarget = 1.0f;
	m_followRate = CAMERA_FOLLOW_RATE;
	m_shakeType = SHAKE_RANDOM;
	m_shakePower = 0.0f;
	m_shakeFrame = 0;
	m_shakeFrameMax = 0;
	m_useBounds = false;
}

void Camera::Update()
{
	// 追いかける位置へ近づく(1フレームで残りの距離の followRate/60)
	m_pos.x += (m_target.x - m_pos.x) * PER_SEC(m_followRate);
	m_pos.y += (m_target.y - m_pos.y) * PER_SEC(m_followRate);

	// 映す範囲の倍率を目標へ近づける(引く時は速く、戻る時は遅く)
	float rate = CAMERA_ZOOM_IN_RATE;
	if (m_viewScaleTarget > m_viewScale) {
		rate = CAMERA_ZOOM_OUT_RATE;
	}
	m_viewScale += (m_viewScaleTarget - m_viewScale) * PER_SEC(rate);

	// ステージの外を映さないようにする
	KeepInBounds();

	// 揺れ(ピクセルをワールドの長さに直す。揺れてもステージの外は映さない)
	m_shakeOffset = { 0.0f, 0.0f };
	if (m_shakeFrame > 0) {
		DirectX::XMFLOAT2 pixel = GetShakePixel();
		float scale = GetScreenScale();
		DirectX::XMFLOAT2 shaken = GetBoundedPos({ m_pos.x + pixel.x / scale, m_pos.y + pixel.y / scale });
		m_shakeOffset = { shaken.x - m_pos.x, shaken.y - m_pos.y };
		m_shakeFrame--;
	}
}

void Camera::SetTarget(float x, float y)
{
	m_target = { x, y };
}

void Camera::SetPos(float x, float y)
{
	m_pos = { x, y };
	m_target = { x, y };
	KeepInBounds();
}

void Camera::SetFollowRate(float rate)
{
	m_followRate = rate;
}

void Camera::SetViewScale(float scale)
{
	m_viewScaleTarget = scale;
}

void Camera::Shake(SHAKE_TYPE type, float power, float second)
{
	// 今の揺れの方が強ければ、今の揺れを続ける(小さい揺れで大きい揺れが消えないように)
	if (m_shakeFrame > 0) {
		float nowPower = m_shakePower * m_shakeFrame / m_shakeFrameMax;
		if (nowPower > power) {
			return;
		}
	}

	int frame = (int)(second * FPS + 0.5f); // 秒 → フレーム数(四捨五入)
	if (frame <= 0) {
		return;
	}
	m_shakeType = type;
	m_shakePower = power;
	m_shakeFrame = frame;
	m_shakeFrameMax = frame;
}

void Camera::Shake(ShakeParam param)
{
	Shake(param.type, param.power, param.second);
}

void Camera::SetBounds(float left, float bottom, float right, float top)
{
	m_useBounds = true;
	m_boundLeft = left;
	m_boundBottom = bottom;
	m_boundRight = right;
	m_boundTop = top;
}

DirectX::XMFLOAT2 Camera::WorldToScreen(DirectX::XMFLOAT2 world)
{
	// カメラからの位置 × 拡大率
	float scale = GetScreenScale();
	float x = (world.x - m_pos.x - m_shakeOffset.x) * scale;
	float y = (world.y - m_pos.y - m_shakeOffset.y) * scale;

	// ピクセル単位に丸める(ドット絵のにじみ防止)
	return { floorf(x + 0.5f), floorf(y + 0.5f) };
}

DirectX::XMFLOAT2 Camera::ScreenToWorld(DirectX::XMFLOAT2 screen)
{
	// WorldToScreen の逆の計算
	float scale = GetScreenScale();
	return { screen.x / scale + m_pos.x + m_shakeOffset.x, screen.y / scale + m_pos.y + m_shakeOffset.y };
}

float Camera::WorldToScreenLength(float length)
{
	return length * GetScreenScale();
}

void Camera::Draw(Object* pObject, float x, float y, float width, float height, DRAW_LAYER layer)
{
	// 画面に映らない物は予約しない(回しても収まるように、対角線の半分で調べる)
	float radius = sqrtf(width * width + height * height) / 2.0f;
	if (!IsInView(x, y, radius)) {
		return;
	}

	// 左下と右上の角をピクセルに丸めてから大きさを決める(引いた時のタイルのすき間防止)
	DirectX::XMFLOAT2 leftBottom = WorldToScreen({ x - width / 2.0f, y - height / 2.0f });
	DirectX::XMFLOAT2 rightTop = WorldToScreen({ x + width / 2.0f, y + height / 2.0f });
	pObject->SetPos((leftBottom.x + rightTop.x) / 2.0f, (leftBottom.y + rightTop.y) / 2.0f, 0.0f);
	pObject->SetSize(rightTop.x - leftBottom.x, rightTop.y - leftBottom.y, 0.0f);
	g_drawList.Add(pObject, layer);
}

float Camera::GetViewLeft()
{
	return m_pos.x - VIEW_WIDTH / 2.0f * m_viewScale;
}

float Camera::GetViewRight()
{
	return m_pos.x + VIEW_WIDTH / 2.0f * m_viewScale;
}

float Camera::GetViewBottom()
{
	return m_pos.y - VIEW_HEIGHT / 2.0f * m_viewScale;
}

float Camera::GetViewTop()
{
	return m_pos.y + VIEW_HEIGHT / 2.0f * m_viewScale;
}

float Camera::GetScreenScale()
{
	// 1ドットが画面で何ピクセルか(普段は PIXEL_SCALE。引くほど小さい)
	return PIXEL_SCALE / m_viewScale;
}

void Camera::KeepInBounds()
{
	m_pos = GetBoundedPos(m_pos);
}

DirectX::XMFLOAT2 Camera::GetBoundedPos(DirectX::XMFLOAT2 pos)
{
	if (!m_useBounds) {
		return pos;
	}

	// 画面の半分の大きさ(ワールド座標)
	float halfW = VIEW_WIDTH / 2.0f * m_viewScale;
	float halfH = VIEW_HEIGHT / 2.0f * m_viewScale;

	// 横：ステージが画面より狭ければ中央、広ければ端で止める
	if (m_boundRight - m_boundLeft <= halfW * 2.0f) {
		pos.x = (m_boundLeft + m_boundRight) / 2.0f;
	}
	else {
		if (pos.x < m_boundLeft + halfW) pos.x = m_boundLeft + halfW;
		if (pos.x > m_boundRight - halfW) pos.x = m_boundRight - halfW;
	}

	// 縦：横と同じ
	if (m_boundTop - m_boundBottom <= halfH * 2.0f) {
		pos.y = (m_boundBottom + m_boundTop) / 2.0f;
	}
	else {
		if (pos.y < m_boundBottom + halfH) pos.y = m_boundBottom + halfH;
		if (pos.y > m_boundTop - halfH) pos.y = m_boundTop - halfH;
	}
	return pos;
}

DirectX::XMFLOAT2 Camera::GetShakePixel()
{
	// 揺れ幅は残りフレームに比例して小さくする
	float power = m_shakePower * m_shakeFrame / m_shakeFrameMax;
	float randomX = rand() / (float)RAND_MAX * 2.0f - 1.0f;	// -1〜1 の乱数
	float randomY = rand() / (float)RAND_MAX * 2.0f - 1.0f;

	switch (m_shakeType) {
	case SHAKE_HORIZONTAL:
		return { power * randomX, 0.0f };
	case SHAKE_VERTICAL:
		return { 0.0f, power * randomY };
	case SHAKE_WAVE:
	{
		// 揺れ始めてからのフレーム数で sin を進める(縦は横の半分の速さ)
		float angle = (m_shakeFrameMax - m_shakeFrame) * SHAKE_WAVE_SPEED;
		return { power * sinf(angle), power * sinf(angle * 0.5f) };
	}
	default: // SHAKE_RANDOM
		return { power * randomX, power * randomY };
	}
}

bool Camera::IsInView(float x, float y, float radius)
{
	// 揺れでずれる分も含めて調べる
	float margin = radius + m_shakePower / GetScreenScale();
	if (x + margin < GetViewLeft()) return false;
	if (x - margin > GetViewRight()) return false;
	if (y + margin < GetViewBottom()) return false;
	if (y - margin > GetViewTop()) return false;
	return true;
}
