#include "gramarye_clay_ui/popup.h"

void ClayUI_PopupInit(ClayUI_PopupState* state) {
    if (!state) return;
    state->isVisible = false;
    state->isDragging = false;
    state->offsetX = 0.0f;
    state->offsetY = 0.0f;
    state->dragStartX = 0.0f;
    state->dragStartY = 0.0f;
}

void ClayUI_PopupStartDrag(ClayUI_PopupState* state, float pointerX, float pointerY) {
    if (!state) return;
    state->isDragging = true;
    state->dragStartX = pointerX;
    state->dragStartY = pointerY;
}

void ClayUI_PopupUpdate(ClayUI_PopupState* state, float pointerX, float pointerY, bool pointerDown, bool pointerPressedThisFrame) {
    if (!state || !state->isVisible) return;

    if (state->isDragging) {
        if (pointerDown) {
            float deltaX = pointerX - state->dragStartX;
            float deltaY = pointerY - state->dragStartY;
            state->offsetX += deltaX;
            state->offsetY += deltaY;
            state->dragStartX = pointerX;
            state->dragStartY = pointerY;
        } else {
            state->isDragging = false;
        }
    }
}

void ClayUI_PopupShow(ClayUI_PopupState* state) {
    if (!state) return;
    state->isVisible = true;
}

void ClayUI_PopupHide(ClayUI_PopupState* state) {
    if (!state) return;
    state->isVisible = false;
    state->isDragging = false;
}

bool ClayUI_PopupIsVisible(ClayUI_PopupState* state) {
    if (!state) return false;
    return state->isVisible;
}

