# gramarye-clay-ui

Reusable Clay UI component library for the Gramarye game engine. Provides helper functions for creating common UI components using the Clay UI system.

## Overview

gramarye-clay-ui provides reusable UI component builders that simplify creating common UI elements like health bars, text labels, and containers using Clay's layout system.

## Features

- **Health Bar Component**: Creates a health bar with background and filled foreground based on health percentage
- **Text Label Component**: Creates styled text labels for displaying information
- **Container Component**: Creates layout containers for grouping UI elements
- **Draggable Popup Component**: Creates a draggable popup window with title bar and close button, styled like Paradox game popups

## Dependencies

- **gramarye-libcore**: Foundation library (for Arena if needed)
- **clay.h**: Clay UI library (provided by parent project)

## Usage

Include the header after including `clay.h`:

```c
#define CLAY_IMPLEMENTATION
#include "clay.h"
#include "gramarye_clay_ui/ui_components.h"
```

### Health Bar

```c
ClayUI_HealthBar(
    CLAY_ID("healthBar"),
    currentHealth,
    maxHealth,
    200.0f,  // width
    30.0f,   // height
    (Clay_Color){255, 0, 0, 255},    // health color (red)
    (Clay_Color){50, 50, 50, 255}    // background color (dark gray)
);
```

### Text Label

```c
ClayUI_TextLabel(
    CLAY_ID("turnCounter"),
    CLAY_STRING("Turn: 5"),
    24.0f,  // font size
    (Clay_Color){255, 255, 255, 255}  // text color (white)
);
```

### Container

```c
CLAY({
    .id = CLAY_ID("hudContainer"),
    .layout = {
        .sizing = {
            .x = CLAY_SIZING_FIXED(250.0f),
            .y = CLAY_SIZING_FIT()
        },
        .padding = CLAY_PADDING_ALL(10.0f),
        .direction = CLAY_TOP_TO_BOTTOM,
        .alignX = CLAY_ALIGN_X_RIGHT,
        .alignY = CLAY_ALIGN_Y_TOP
    },
    .floating = {
        .attachTo = CLAY_ID("root")
    }
}) {
    // Add children here
}
```

### Draggable Popup

The popup component provides a draggable window with a title bar and close button. The popup content area is hollow and ready to accept custom content.

```c
#include "gramarye_clay_ui/popup.h"
#include "gramarye_clay_ui/popup_render.h"

ClayUI_PopupState popupState;
ClayUI_PopupInit(&popupState);

ClayUI_PopupConfig popupConfig = {
    .popupId = CLAY_ID("popup"),
    .titleBarId = CLAY_ID("popupTitleBar"),
    .closeButtonId = CLAY_ID("popupCloseButton"),
    .contentId = CLAY_ID("popupContent"),
    .width = 400.0f,
    .height = 300.0f,
    .titleBarHeight = 40.0f,
    .closeButtonSize = 28.0f,
    .backgroundColor = (Clay_Color){45, 45, 48, 255},
    .titleBarColor = (Clay_Color){60, 60, 65, 255},
    .borderColor = (Clay_Color){80, 80, 85, 255},
    .closeButtonColor = (Clay_Color){100, 100, 105, 255},
    .closeButtonHoverColor = (Clay_Color){200, 50, 50, 255},
    .titleText = CLAY_STRING("Popup Title"),
    .titleFontSize = 18,
    .titleTextColor = (Clay_Color){255, 255, 255, 255}
};

ClayUI_PopupShow(&popupState);

Clay_BeginLayout();
Clay_SetPointerState((Clay_Vector2){mouseX, mouseY}, mouseDown);
ClayUI_RenderPopup(&popupState, &popupConfig);
Clay_RenderCommandArray renderCommands = Clay_EndLayout();

bool closeClicked = false;
ClayUI_UpdatePopupInteractions(&popupState, &popupConfig, 
                                (Clay_Vector2){mouseX, mouseY}, 
                                mouseDown, mousePressedThisFrame, 
                                &closeClicked);
if (closeClicked) {
    ClayUI_PopupHide(&popupState);
}
```

The popup can be dragged by clicking and holding the title bar. The close button (×) dismisses the popup when clicked.

## Architecture

The library provides helper functions that use Clay's `CLAY()` macro to create UI elements. Components are designed to be composable and work within Clay's layout system.

The popup component uses floating elements to position itself relative to the root, and tracks pointer state to enable dragging functionality.

## Integration

This module is typically used via FetchContent or as a subdirectory in the main gramarye project. The parent project must provide `clay.h` before including this library's headers.

