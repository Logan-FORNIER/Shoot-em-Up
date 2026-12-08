#include "pch.h"
#include "Drawable.h"

Drawable::Drawable(Vector2 size, Color color)
{
	m_position = { 0, 0 };
	m_size = size;
	m_color = color;
}

void Drawable::SetColor(Color color)
{
	m_color = color;
}

void Drawable::SetPosition(Vector2 position, Vector2 anchor)
{
	m_position = position - m_size * anchor;
}

Vector2 Drawable::GetPosition(Vector2 anchor) const
{
	return m_position + m_size * anchor;
}

void Drawable::Move(Vector2 translation)
{
	m_position = m_position + translation;

}

