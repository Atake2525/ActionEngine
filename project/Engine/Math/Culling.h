#pragma once

struct CullingTemplate {
	float drawHeight;
};

inline CullingTemplate operator+(const CullingTemplate& a, const CullingTemplate& b) { return { a.drawHeight + b.drawHeight }; }

inline CullingTemplate operator+=(CullingTemplate& a, const CullingTemplate& b) { return { a.drawHeight += b.drawHeight }; }
