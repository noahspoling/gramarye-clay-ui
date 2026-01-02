#ifndef GRAMARYE_CLAY_UI_COMPONENTS_H
#define GRAMARYE_CLAY_UI_COMPONENTS_H

#include <stdint.h>

// This header provides reusable Clay UI component builders.
// It must be included after clay.h has been included (and CLAY_IMPLEMENTATION defined if needed).

#ifndef CLAY_HEADER
#error "clay.h must be included before gramarye_clay_ui/ui_components.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Health Bar Component
// Creates a health bar with background and filled foreground based on health percentage.
// The health bar consists of:
// - A background container (full width)
// - A floating foreground rectangle (width = current/max * total width) positioned on top
//
// Usage:
//   CLAYUI_HealthBar(CLAY_ID("healthBar"), currentHealth, maxHealth, 200.0f, 30.0f,
//                    (Clay_Color){255, 0, 0, 255}, (Clay_Color){50, 50, 50, 255});
#define CLAYUI_HealthBar(id, current, max, width, height, healthColor, bgColor) \
    CLAY({ \
        .id = id, \
        .layout = { \
            .sizing = { \
                .width = CLAY_SIZING_FIXED(width), \
                .height = CLAY_SIZING_FIXED(height) \
            }, \
            .padding = {0, 0, 0, 0}, \
            .childGap = 0, \
            .childAlignment = {CLAY_ALIGN_X_LEFT, CLAY_ALIGN_Y_TOP}, \
            .layoutDirection = CLAY_LEFT_TO_RIGHT \
        }, \
        .backgroundColor = bgColor \
    }) { \
        CLAY({ \
            .layout = { \
                .sizing = { \
                    .width = CLAY_SIZING_FIXED((current) > 0.0f ? ((current) / (max)) * (width) : 0.0f), \
                    .height = CLAY_SIZING_FIXED(height) \
                } \
            }, \
            .backgroundColor = healthColor, \
            .floating = { \
                .attachTo = CLAY_ATTACH_TO_PARENT, \
                .attachPoints = {CLAY_ATTACH_POINT_LEFT_TOP, CLAY_ATTACH_POINT_LEFT_TOP}, \
                .offset = {0, 0}, \
                .expand = {0, 0}, \
                .zIndex = 1 \
            } \
        }); \
    }

// Text Label Component
// Creates a styled text label for displaying information.
//
// Usage:
//   CLAYUI_TextLabel(CLAY_ID("turnCounter"), CLAY_STRING("Turn: 5"), 24.0f, (Clay_Color){255, 255, 255, 255});
#define CLAYUI_TextLabel(id, text, fontSize, textColor) \
    CLAY_TEXT(text, CLAY_TEXT_CONFIG( \
        .textColor = textColor, \
        .fontSize = (uint16_t)(fontSize), \
        .fontId = 0, \
        .letterSpacing = 0, \
        .lineHeight = (uint16_t)(fontSize), \
        .wrapMode = CLAY_TEXT_WRAP_NONE, \
        .textAlignment = CLAY_TEXT_ALIGN_LEFT \
    ))

// Container Component Helper
// Creates a container for grouping UI elements with specified layout direction and padding.
// This is a convenience macro that sets up common container configurations.
//
// Usage:
//   CLAYUI_Container(CLAY_ID("hudContainer"), CLAY_TOP_TO_BOTTOM, 10.0f, 250.0f, CLAY_SIZING_FIT()) {
//       // children here
//   }
#define CLAYUI_Container(id, direction, padding, width, heightSizing) \
    CLAY({ \
        .id = id, \
        .layout = { \
            .sizing = { \
                .width = CLAY_SIZING_FIXED(width), \
                .height = heightSizing \
            }, \
            .padding = CLAY_PADDING_ALL(padding), \
            .childGap = 5, \
            .childAlignment = {CLAY_ALIGN_X_LEFT, CLAY_ALIGN_Y_TOP}, \
            .layoutDirection = direction \
        } \
    })

#ifdef __cplusplus
}
#endif

#endif // GRAMARYE_CLAY_UI_COMPONENTS_H

