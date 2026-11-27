#pragma once
#include "renderer.h"
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>
#include "core/systems/window.h"

typedef struct Version {
    uint8 major;
    uint8 minor;
    uint8 patch;
} Version;

typedef enum RendererFramesInFlight {
    RENDERER_FRAMES_IN_FLIGHT_SINGLE_BUFFER = 1,
    RENDERER_FRAMES_IN_FLIGHT_DOUBLE_BUFFERED = 2,
    RENDERER_FRAMES_IN_FLIGHT_TRIPPLE_BUFFERED = 3,
}RendererFramesInFlight;

typedef struct  RendererConfig {
    const char* appName;
    const char* engineName;
    Version engineVersion;
    Version appVersion;
    bool8 enableValidation;

    RendererFramesInFlight framesInFlight;
    uint32 maxPresentTargets;
    uint32 maxRenderTargets;
    void* platformState;
} RendererConfig;

bool8 rendererStartup(uint64* memoryRequirement, void* state, void* config);
void rendererShutdown(void* state);

typedef enum WindowSurfaceFormat {
    SURFACE_FORMAT_AUTO,
    SURFACE_FORMAT_SDR,
    SURFACE_FORMAT_HDR10,
} WindowSurfaceFormat;

typedef enum WindowPresentMode {
    WINDOW_PRESENT_MODE_IMMEDIATE,
    WINDOW_PRESENT_MODE_DOUBLE_BUFFERED, // VSYNC
    WINDOW_PRESENT_MODE_TRIPPLE_BUFFERED, // cooler VSYNC
} WindowPresentMode;
typedef struct PresentTargetConfig {
    WindowSurfaceFormat format;
    WindowPresentMode presentMode;
    uint32 requestedWidth;
    uint32 requestedHeight;
    bool8 transferDestination;
} PresentTargetConfig;
PresentTargetHandle presentTargetCreate(WindowID window, PresentTargetConfig config);

typedef enum ImageRenderTargetPersistType {
    IMAGE_RENDER_TARGET_PERSIST_UNTIL_PRESENTED, // multiple images in flight, discarded after present
    IMAGE_RENDER_TARGET_PERSIST_ACROSS_FRAMES, // multiple images in flight
    IMAGE_RENDER_TARGET_DISCARD_AFTER_USE, // one image in flight
} ImageRenderTargetPersistType;
typedef struct ImageRenderTargetFlags {
    bool32 hasColor : 1;
    bool32 hasDepth : 1;
    bool32 hasStencil : 1;
    bool32 resizable : 1; // contents are not guaranteed to remain valid after resize
} ImageRenderTargetFlags;
typedef struct ImageRenderTargetConfig {
    uint32 width;
    uint32 height;
    VkFormat format;
    VkFormat depthStencilFormat; // use findSupportedDepthFormat for selecting format
    VkImageUsageFlags usage;
    VkSampleCountFlagBits samples;

    ImageRenderTargetPersistType persistType;
    ImageRenderTargetFlags flags;
} ImageRenderTargetConfig;

typedef struct PresentRenderTargetConfig {
    VkFormat depthStencilFormat;
    ImageRenderTargetFlags flags; // hasColor always implied
    ImageRenderTargetPersistType persistType;
} PresentRenderTargetConfig;

RenderTargetHandle renderTargetCreateFromPresentTarget(PresentTargetHandle handle, PresentRenderTargetConfig config);
RenderTargetHandle renderTargetCreateImage(ImageRenderTargetConfig config);

VkExtent2D renderTargetGetSize(RenderTargetHandle handle);
bool8 renderTargetResize(RenderTargetHandle handle, uint32 width, uint32 height);
void renderTargetDestroy(RenderTargetHandle handle);