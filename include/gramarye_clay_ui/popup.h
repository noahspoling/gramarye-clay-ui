#ifndef GRAMARYE_CLAY_UI_POPUP_H
#define GRAMARYE_CLAY_UI_POPUP_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ClayUI_PopupState {
    bool isVisible;
    bool isDragging;
    float offsetX;
    float offsetY;
    float dragStartX;
    float dragStartY;
} ClayUI_PopupState;

void ClayUI_PopupInit(ClayUI_PopupState* state);
void ClayUI_PopupUpdate(ClayUI_PopupState* state, float pointerX, float pointerY, bool pointerDown, bool pointerPressedThisFrame);
void ClayUI_PopupStartDrag(ClayUI_PopupState* state, float pointerX, float pointerY);
void ClayUI_PopupShow(ClayUI_PopupState* state);
void ClayUI_PopupHide(ClayUI_PopupState* state);
bool ClayUI_PopupIsVisible(ClayUI_PopupState* state);

#ifdef __cplusplus
}
#endif

#endif

