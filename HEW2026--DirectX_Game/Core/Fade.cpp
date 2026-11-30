#include "Fade.h"
#include "Config.h"
#include "Renderer.h" // SCREEN_WIDTH, SCREEN_HEIGHT

// 秒 → フレーム数(四捨五入)
static int SecondToFrame(float second)
{
	return (int)(second * FPS + 0.5f);
}

void Fade::Init()
{
	m_image.Init("asset/white.png");
	m_image.SetPos(0.0f, 0.0f, 0.0f);
	m_image.SetSize(SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f);
	m_state = FADE_NONE;
	m_frame = 0;
	m_frameMax = 0;
	m_alpha = 0.0f;
	SetColor(0.0f, 0.0f, 0.0f);
}

void Fade::Update()
{
	if (m_state != FADE_OUT && m_state != FADE_IN) {
		return;
	}

	m_frame--;
	float rate = 1.0f;	// 進み具合(0.0:始め、1.0:終わり)
	if (m_frameMax > 0) {
		rate = 1.0f - (float)m_frame / m_frameMax;
	}

	if (m_state == FADE_OUT) {
		m_alpha = rate;
		if (m_frame <= 0) {
			m_state = FADE_COVERED;
		}
	}
	else {
		m_alpha = 1.0f - rate;
		if (m_frame <= 0) {
			m_state = FADE_NONE;
		}
	}
}

void Fade::Draw()
{
	if (m_alpha <= 0.0f) {
		return;
	}
	m_image.SetColor(m_red, m_green, m_blue, m_alpha);
	m_image.Draw();
}

void Fade::Uninit()
{
	m_image.Uninit();
}

void Fade::StartOut(float second)
{
	m_frameMax = SecondToFrame(second);
	m_frame = m_frameMax;
	m_alpha = 0.0f;
	m_state = FADE_OUT;

	// 0秒ならすぐに覆う
	if (m_frameMax <= 0) {
		m_alpha = 1.0f;
		m_state = FADE_COVERED;
	}
}

void Fade::StartIn(float second)
{
	m_frameMax = SecondToFrame(second);
	m_frame = m_frameMax;
	m_alpha = 1.0f;
	m_state = FADE_IN;

	// 0秒ならすぐに外す
	if (m_frameMax <= 0) {
		m_alpha = 0.0f;
		m_state = FADE_NONE;
	}
}

void Fade::SetColor(float r, float g, float b)
{
	m_red = r;
	m_green = g;
	m_blue = b;
}

FADE_STATE Fade::GetState()
{
	return m_state;
}

bool Fade::IsFading()
{
	return m_state != FADE_NONE;
}
