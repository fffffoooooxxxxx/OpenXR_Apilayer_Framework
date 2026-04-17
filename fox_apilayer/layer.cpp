// layer.cpp - Fox API Layer implementation
//
// This is where you implement custom logic by overriding OpenXrApi virtual methods.
// The default implementation just logs and forwards to the upstream runtime/layer.
//
#include "pch.h"
#include "dispatch.h"

namespace fox_layer {

    class FoxApiLayer : public OpenXrApi {
    public:
        FoxApiLayer() {
            FOX_LOG_INFO("FoxApiLayer instance created");
        }

        ~FoxApiLayer() override {
            FOX_LOG_INFO("FoxApiLayer instance destroyed");
        }

        // ===== Override methods here to add custom behavior =====
        // By default, all methods log and forward to the runtime.
        // Override specific methods to inject custom logic.

        XrResult xrCreateInstance(const XrInstanceCreateInfo* createInfo) override {
            FOX_LOG_INFO("[FoxApiLayer] xrCreateInstance - layer is active and chained!");
            if (createInfo && createInfo->applicationInfo.applicationName[0]) {
                FOX_LOG_INFO("[FoxApiLayer] Serving application: %s", createInfo->applicationInfo.applicationName);
            }
            return OpenXrApi::xrCreateInstance(createInfo);
        }

        XrResult xrDestroyInstance(XrInstance instance) override {
            FOX_LOG_INFO("[FoxApiLayer] xrDestroyInstance - cleaning up layer resources");
            return OpenXrApi::xrDestroyInstance(instance);
        }

        XrResult xrCreateSession(XrInstance instance, const XrSessionCreateInfo* createInfo, XrSession* session) override {
            FOX_LOG_INFO("[FoxApiLayer] xrCreateSession - session being created");
            XrResult result = OpenXrApi::xrCreateSession(instance, createInfo, session);
            if (XR_SUCCEEDED(result)) {
                FOX_LOG_INFO("[FoxApiLayer] Session created successfully: %llu", (uint64_t)*session);
            }
            return result;
        }

        XrResult xrDestroySession(XrSession session) override {
            FOX_LOG_INFO("[FoxApiLayer] xrDestroySession(session=%llu)", (uint64_t)session);
            return OpenXrApi::xrDestroySession(session);
        }

        XrResult xrBeginSession(XrSession session, const XrSessionBeginInfo* beginInfo) override {
            FOX_LOG_INFO("[FoxApiLayer] xrBeginSession(viewConfigurationType=%d)",
                         beginInfo ? beginInfo->primaryViewConfigurationType : -1);
            return OpenXrApi::xrBeginSession(session, beginInfo);
        }

        XrResult xrEndSession(XrSession session) override {
            FOX_LOG_INFO("[FoxApiLayer] xrEndSession");
            return OpenXrApi::xrEndSession(session);
        }

        XrResult xrGetSystem(XrInstance instance, const XrSystemGetInfo* getInfo, XrSystemId* systemId) override {
            FOX_LOG_INFO("[FoxApiLayer] xrGetSystem");
            XrResult result = OpenXrApi::xrGetSystem(instance, getInfo, systemId);
            if (XR_SUCCEEDED(result) && systemId) {
                FOX_LOG_INFO("[FoxApiLayer] System acquired: %llu", (uint64_t)*systemId);
            }
            return result;
        }

        XrResult xrCreateSwapchain(XrSession session, const XrSwapchainCreateInfo* createInfo, XrSwapchain* swapchain) override {
            FOX_LOG_INFO("[FoxApiLayer] xrCreateSwapchain(width=%u, height=%u, sampleCount=%u, faceCount=%u, arraySize=%u)",
                         createInfo ? createInfo->width : 0,
                         createInfo ? createInfo->height : 0,
                         createInfo ? createInfo->sampleCount : 0,
                         createInfo ? createInfo->faceCount : 0,
                         createInfo ? createInfo->arraySize : 0);
            return OpenXrApi::xrCreateSwapchain(session, createInfo, swapchain);
        }

        // Add more overrides here as needed...
        // Example:
        //
        // XrResult xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo) override {
        //     // Custom pre-processing
        //     FOX_LOG_DEBUG("[FoxApiLayer] xrEndFrame - custom logic here");
        //     // Call upstream
        //     return OpenXrApi::xrEndFrame(session, frameEndInfo);
        // }
    };

    // Factory function
    OpenXrApi* CreateLayerInstance() {
        return new FoxApiLayer();
    }

} // namespace fox_layer
