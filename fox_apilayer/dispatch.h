// dispatch.h - OpenXR API dispatch table and base class for fox_apilayer
#pragma once

#include "pch.h"
#include "fox_log.h"

namespace fox_layer {

    // Layer identification
    static const std::string LayerName = "XR_APILAYER_FOX_apilayer";
    static const std::string LayerPrettyName = "Fox API Layer";
    static const uint32_t LayerVersion = 1;

    // Base class for the OpenXR API dispatch. Stores upstream function pointers
    // and provides virtual methods that can be overridden to intercept calls.
    class OpenXrApi {
    public:
        OpenXrApi() = default;
        virtual ~OpenXrApi() = default;

        // Initialize dispatch table by querying upstream xrGetInstanceProcAddr
        void SetGetInstanceProcAddr(PFN_xrGetInstanceProcAddr getInstanceProcAddr, XrInstance instance);

        // Get the upstream xrGetInstanceProcAddr
        PFN_xrGetInstanceProcAddr GetNextGetInstanceProcAddr() const { return m_nextGetInstanceProcAddr; }
        XrInstance GetInstance() const { return m_instance; }

        // ===== Virtual API methods (override in derived class to intercept) =====

        // Instance
        virtual XrResult xrGetInstanceProcAddr(XrInstance instance, const char* name, PFN_xrVoidFunction* function);
        virtual XrResult xrCreateInstance(const XrInstanceCreateInfo* createInfo);
        virtual XrResult xrDestroyInstance(XrInstance instance);
        virtual XrResult xrGetInstanceProperties(XrInstance instance, XrInstanceProperties* instanceProperties);
        virtual XrResult xrPollEvent(XrInstance instance, XrEventDataBuffer* eventData);
        virtual XrResult xrResultToString(XrInstance instance, XrResult value, char buffer[XR_MAX_RESULT_STRING_SIZE]);
        virtual XrResult xrStructureTypeToString(XrInstance instance, XrStructureType value, char buffer[XR_MAX_STRUCTURE_NAME_SIZE]);

        // System
        virtual XrResult xrGetSystem(XrInstance instance, const XrSystemGetInfo* getInfo, XrSystemId* systemId);
        virtual XrResult xrGetSystemProperties(XrInstance instance, XrSystemId systemId, XrSystemProperties* properties);
        virtual XrResult xrEnumerateEnvironmentBlendModes(XrInstance instance, XrSystemId systemId, XrViewConfigurationType viewConfigurationType, uint32_t environmentBlendModeCapacityInput, uint32_t* environmentBlendModeCountOutput, XrEnvironmentBlendMode* environmentBlendModes);

        // Session
        virtual XrResult xrCreateSession(XrInstance instance, const XrSessionCreateInfo* createInfo, XrSession* session);
        virtual XrResult xrDestroySession(XrSession session);
        virtual XrResult xrBeginSession(XrSession session, const XrSessionBeginInfo* beginInfo);
        virtual XrResult xrEndSession(XrSession session);
        virtual XrResult xrRequestExitSession(XrSession session);

        // Frame
        virtual XrResult xrWaitFrame(XrSession session, const XrFrameWaitInfo* frameWaitInfo, XrFrameState* frameState);
        virtual XrResult xrBeginFrame(XrSession session, const XrFrameBeginInfo* frameBeginInfo);
        virtual XrResult xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo);

        // Space
        virtual XrResult xrEnumerateReferenceSpaces(XrSession session, uint32_t spaceCapacityInput, uint32_t* spaceCountOutput, XrReferenceSpaceType* spaces);
        virtual XrResult xrCreateReferenceSpace(XrSession session, const XrReferenceSpaceCreateInfo* createInfo, XrSpace* space);
        virtual XrResult xrGetReferenceSpaceBoundsRect(XrSession session, XrReferenceSpaceType referenceSpaceType, XrExtent2Df* bounds);
        virtual XrResult xrCreateActionSpace(XrSession session, const XrActionSpaceCreateInfo* createInfo, XrSpace* space);
        virtual XrResult xrLocateSpace(XrSpace space, XrSpace baseSpace, XrTime time, XrSpaceLocation* location);
        virtual XrResult xrDestroySpace(XrSpace space);

        // View
        virtual XrResult xrEnumerateViewConfigurations(XrInstance instance, XrSystemId systemId, uint32_t viewConfigurationTypeCapacityInput, uint32_t* viewConfigurationTypeCountOutput, XrViewConfigurationType* viewConfigurationTypes);
        virtual XrResult xrGetViewConfigurationProperties(XrInstance instance, XrSystemId systemId, XrViewConfigurationType viewConfigurationType, XrViewConfigurationProperties* configurationProperties);
        virtual XrResult xrEnumerateViewConfigurationViews(XrInstance instance, XrSystemId systemId, XrViewConfigurationType viewConfigurationType, uint32_t viewCapacityInput, uint32_t* viewCountOutput, XrViewConfigurationView* views);
        virtual XrResult xrLocateViews(XrSession session, const XrViewLocateInfo* viewLocateInfo, XrViewState* viewState, uint32_t viewCapacityInput, uint32_t* viewCountOutput, XrView* views);

        // Swapchain
        virtual XrResult xrEnumerateSwapchainFormats(XrSession session, uint32_t formatCapacityInput, uint32_t* formatCountOutput, int64_t* formats);
        virtual XrResult xrCreateSwapchain(XrSession session, const XrSwapchainCreateInfo* createInfo, XrSwapchain* swapchain);
        virtual XrResult xrDestroySwapchain(XrSwapchain swapchain);
        virtual XrResult xrEnumerateSwapchainImages(XrSwapchain swapchain, uint32_t imageCapacityInput, uint32_t* imageCountOutput, XrSwapchainImageBaseHeader* images);
        virtual XrResult xrAcquireSwapchainImage(XrSwapchain swapchain, const XrSwapchainImageAcquireInfo* acquireInfo, uint32_t* index);
        virtual XrResult xrWaitSwapchainImage(XrSwapchain swapchain, const XrSwapchainImageWaitInfo* waitInfo);
        virtual XrResult xrReleaseSwapchainImage(XrSwapchain swapchain, const XrSwapchainImageReleaseInfo* releaseInfo);

        // Path
        virtual XrResult xrStringToPath(XrInstance instance, const char* pathString, XrPath* path);
        virtual XrResult xrPathToString(XrInstance instance, XrPath path, uint32_t bufferCapacityInput, uint32_t* bufferCountOutput, char* buffer);

        // Action
        virtual XrResult xrCreateActionSet(XrInstance instance, const XrActionSetCreateInfo* createInfo, XrActionSet* actionSet);
        virtual XrResult xrDestroyActionSet(XrActionSet actionSet);
        virtual XrResult xrCreateAction(XrActionSet actionSet, const XrActionCreateInfo* createInfo, XrAction* action);
        virtual XrResult xrDestroyAction(XrAction action);
        virtual XrResult xrSuggestInteractionProfileBindings(XrInstance instance, const XrInteractionProfileSuggestedBinding* suggestedBindings);
        virtual XrResult xrAttachSessionActionSets(XrSession session, const XrSessionActionSetsAttachInfo* attachInfo);
        virtual XrResult xrGetCurrentInteractionProfile(XrSession session, XrPath topLevelUserPath, XrInteractionProfileState* interactionProfile);
        virtual XrResult xrGetActionStateBoolean(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStateBoolean* state);
        virtual XrResult xrGetActionStateFloat(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStateFloat* state);
        virtual XrResult xrGetActionStateVector2f(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStateVector2f* state);
        virtual XrResult xrGetActionStatePose(XrSession session, const XrActionStateGetInfo* getInfo, XrActionStatePose* state);
        virtual XrResult xrSyncActions(XrSession session, const XrActionsSyncInfo* syncInfo);
        virtual XrResult xrEnumerateBoundSourcesForAction(XrSession session, const XrBoundSourcesForActionEnumerateInfo* enumerateInfo, uint32_t sourceCapacityInput, uint32_t* sourceCountOutput, XrPath* sources);
        virtual XrResult xrGetInputSourceLocalizedName(XrSession session, const XrInputSourceLocalizedNameGetInfo* getInfo, uint32_t bufferCapacityInput, uint32_t* bufferCountOutput, char* buffer);

        // Haptics
        virtual XrResult xrApplyHapticFeedback(XrSession session, const XrHapticActionInfo* hapticActionInfo, const XrHapticBaseHeader* hapticFeedback);
        virtual XrResult xrStopHapticFeedback(XrSession session, const XrHapticActionInfo* hapticActionInfo);

    protected:
        XrInstance m_instance{XR_NULL_HANDLE};
        PFN_xrGetInstanceProcAddr m_nextGetInstanceProcAddr{nullptr};

        // Upstream function pointers (populated by SetGetInstanceProcAddr)
        PFN_xrDestroyInstance m_xrDestroyInstance{nullptr};
        PFN_xrGetInstanceProperties m_xrGetInstanceProperties{nullptr};
        PFN_xrPollEvent m_xrPollEvent{nullptr};
        PFN_xrResultToString m_xrResultToString{nullptr};
        PFN_xrStructureTypeToString m_xrStructureTypeToString{nullptr};
        PFN_xrGetSystem m_xrGetSystem{nullptr};
        PFN_xrGetSystemProperties m_xrGetSystemProperties{nullptr};
        PFN_xrEnumerateEnvironmentBlendModes m_xrEnumerateEnvironmentBlendModes{nullptr};
        PFN_xrCreateSession m_xrCreateSession{nullptr};
        PFN_xrDestroySession m_xrDestroySession{nullptr};
        PFN_xrBeginSession m_xrBeginSession{nullptr};
        PFN_xrEndSession m_xrEndSession{nullptr};
        PFN_xrRequestExitSession m_xrRequestExitSession{nullptr};
        PFN_xrWaitFrame m_xrWaitFrame{nullptr};
        PFN_xrBeginFrame m_xrBeginFrame{nullptr};
        PFN_xrEndFrame m_xrEndFrame{nullptr};
        PFN_xrEnumerateReferenceSpaces m_xrEnumerateReferenceSpaces{nullptr};
        PFN_xrCreateReferenceSpace m_xrCreateReferenceSpace{nullptr};
        PFN_xrGetReferenceSpaceBoundsRect m_xrGetReferenceSpaceBoundsRect{nullptr};
        PFN_xrCreateActionSpace m_xrCreateActionSpace{nullptr};
        PFN_xrLocateSpace m_xrLocateSpace{nullptr};
        PFN_xrDestroySpace m_xrDestroySpace{nullptr};
        PFN_xrEnumerateViewConfigurations m_xrEnumerateViewConfigurations{nullptr};
        PFN_xrGetViewConfigurationProperties m_xrGetViewConfigurationProperties{nullptr};
        PFN_xrEnumerateViewConfigurationViews m_xrEnumerateViewConfigurationViews{nullptr};
        PFN_xrLocateViews m_xrLocateViews{nullptr};
        PFN_xrEnumerateSwapchainFormats m_xrEnumerateSwapchainFormats{nullptr};
        PFN_xrCreateSwapchain m_xrCreateSwapchain{nullptr};
        PFN_xrDestroySwapchain m_xrDestroySwapchain{nullptr};
        PFN_xrEnumerateSwapchainImages m_xrEnumerateSwapchainImages{nullptr};
        PFN_xrAcquireSwapchainImage m_xrAcquireSwapchainImage{nullptr};
        PFN_xrWaitSwapchainImage m_xrWaitSwapchainImage{nullptr};
        PFN_xrReleaseSwapchainImage m_xrReleaseSwapchainImage{nullptr};
        PFN_xrStringToPath m_xrStringToPath{nullptr};
        PFN_xrPathToString m_xrPathToString{nullptr};
        PFN_xrCreateActionSet m_xrCreateActionSet{nullptr};
        PFN_xrDestroyActionSet m_xrDestroyActionSet{nullptr};
        PFN_xrCreateAction m_xrCreateAction{nullptr};
        PFN_xrDestroyAction m_xrDestroyAction{nullptr};
        PFN_xrSuggestInteractionProfileBindings m_xrSuggestInteractionProfileBindings{nullptr};
        PFN_xrAttachSessionActionSets m_xrAttachSessionActionSets{nullptr};
        PFN_xrGetCurrentInteractionProfile m_xrGetCurrentInteractionProfile{nullptr};
        PFN_xrGetActionStateBoolean m_xrGetActionStateBoolean{nullptr};
        PFN_xrGetActionStateFloat m_xrGetActionStateFloat{nullptr};
        PFN_xrGetActionStateVector2f m_xrGetActionStateVector2f{nullptr};
        PFN_xrGetActionStatePose m_xrGetActionStatePose{nullptr};
        PFN_xrSyncActions m_xrSyncActions{nullptr};
        PFN_xrEnumerateBoundSourcesForAction m_xrEnumerateBoundSourcesForAction{nullptr};
        PFN_xrGetInputSourceLocalizedName m_xrGetInputSourceLocalizedName{nullptr};
        PFN_xrApplyHapticFeedback m_xrApplyHapticFeedback{nullptr};
        PFN_xrStopHapticFeedback m_xrStopHapticFeedback{nullptr};
    };

    // Get the singleton layer instance
    OpenXrApi* GetInstance();

    // Reset the singleton
    void ResetInstance();

    // Create the actual layer implementation (defined in layer.cpp)
    OpenXrApi* CreateLayerInstance();

} // namespace fox_layer
