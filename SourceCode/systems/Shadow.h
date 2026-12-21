#ifndef SHADOW_H_INCLUDED
#define SHADOW_H_INCLUDED

// 在 (x, y) 畫一個扁扁的半透明黑色橢圓當影子，width 是橢圓的寬度。
// 東西都畫在影子上面，看起來就像站在地上，有一點立體感（2.5D）
void draw_shadow(double x, double y, double width, float darkness = 0.35f);

#endif
