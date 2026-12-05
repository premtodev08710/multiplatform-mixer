cmake_minimum_required(VERSION 3.22)

project(MixPracticeStudio VERSION 1.0.2 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable Static C/C++ Runtime on MSVC (/MT) for standalone portability and Windows 7+ compatibility
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

if(APPLE)
    enable_language(OBJCXX)
    set(CMAKE_OBJCXX_STANDARD 17)
    set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)
endif()

# Add local JUCE 8 framework dependency
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/JUCE/CMakeLists.txt")
    add_subdirectory(external/JUCE)
else()
    message(FATAL_ERROR "JUCE not found in external/JUCE. Please clone JUCE 8.0.15 into external/JUCE.")
endif()

#==============================================================================
# Common Sources and Libraries
set(MPS_COMMON_SOURCES
    # Core DSP & Transport (Pure C++ / cross-platform)
    Source/Core/AppEdition.h
    Source/Core/DspMath.h
    Source/Core/ChannelDsp.h
    Source/Core/EffectsDsp.h
    Source/Core/EffectsDsp.cpp
    Source/Core/MixerParams.h
    Source/Core/MixEngine.h
    Source/Core/MixEngine.cpp
    Source/Core/TimelineStreamer.h
    Source/Core/TimelineStreamer.cpp
    Source/Core/SincResampler.h
    Source/Core/SincResampler.cpp

    # Audio IO & File Streaming
    Source/Audio/AudioFileTrack.h
    Source/Audio/AudioFileTrack.cpp
    Source/Audio/AudioEngine.h
    Source/Audio/AudioEngine.cpp

    # Model & Project Storage
    Source/Model/ProjectModel.h
    Source/Model/ProjectModel.cpp

    # Network Remote Control (Behringer X32 OSC Protocol), Telemetry & AdMob
    Source/Network/X32OscClient.h
    Source/Network/X32OscClient.cpp
    Source/Network/InstallTelemetry.h
    Source/Network/InstallTelemetry.cpp
    Source/Network/AdMobManager.h
    Source/Network/AdMobManager.cpp

    # UI Components
    Source/UI/ConsoleLookAndFeel.h
    Source/UI/ConsoleLookAndFeel.cpp
    Source/UI/ConsoleDial.h
    Source/UI/ConsoleDial.cpp
    Source/UI/TrapezoidPanIndicator.h
    Source/UI/TrapezoidPanIndicator.cpp
    Source/UI/TransferCurveGraph.h
    Source/UI/TransferCurveGraph.cpp
    Source/UI/GainReductionMeter.h
    Source/UI/GainReductionMeter.cpp
    Source/UI/BankSelectorBar.h
    Source/UI/BankSelectorBar.cpp
    Source/UI/SignalFlowDiagram.h
    Source/UI/SignalFlowDiagram.cpp
    Source/UI/LedMeter.h
    Source/UI/LedMeter.cpp
    Source/UI/InteractiveEqGraph.h
    Source/UI/InteractiveEqGraph.cpp
    Source/UI/ChannelStripComponent.h
    Source/UI/ChannelStripComponent.cpp
    Source/UI/TimelineRangeComponent.h
    Source/UI/TimelineRangeComponent.cpp
    Source/UI/TransportBar.h
    Source/UI/TransportBar.cpp
    Source/UI/HomeScreen.h
    Source/UI/HomeScreen.cpp
    Source/UI/DetailScreen.h
    Source/UI/DetailScreen.cpp
    Source/UI/EffectsScreen.h
    Source/UI/EffectsScreen.cpp
    Source/UI/FxFaceplateComponent.h
    Source/UI/FxFaceplateComponent.cpp
    Source/UI/TracksScreen.h
    Source/UI/TracksScreen.cpp
    Source/UI/ScenesScreen.h
    Source/UI/ScenesScreen.cpp
    Source/UI/SetupScreen.h
    Source/UI/SetupScreen.cpp
    Source/UI/MainComponent.h
    Source/UI/MainComponent.cpp
    Source/UI/SponsorOverlay.h
    Source/UI/SponsorOverlay.cpp

    # Application Entry
    Source/Main.cpp
)

set(MPS_COMMON_LIBRARIES
    juce::juce_audio_basics
    juce::juce_audio_devices
    juce::juce_audio_formats
    juce::juce_audio_processors
    juce::juce_audio_utils
    juce::juce_core
    juce::juce_data_structures
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
    juce::juce_gui_extra
)

if(APPLE)
    list(APPEND MPS_COMMON_SOURCES Source/Audio/AppleAudioFileStaging.mm)
endif()

#==============================================================================
# Main GUI Application (Free Edition)
option(MPS_ANDROID_PRO "Build the paid Android listing with all Pro features" OFF)
option(MPS_APPLE_APPSTORE "Enable Apple App Store signing/sandbox configuration" OFF)
set(MPS_BUILD_NUMBER "1" CACHE STRING "Apple CFBundleVersion build number")
set(MPS_APP_ICON "Resources/app_icon.png")
if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    set(MPS_APP_ICON "Resources/app_icon_ios_1024.png")
endif()
set(MPS_MAIN_PRO_VERSION 0)
if(ANDROID AND MPS_ANDROID_PRO)
    set(MPS_MAIN_PRO_VERSION 1)
endif()
juce_add_gui_app(MixPracticeStudio
    PRODUCT_NAME "Mix Practice Studio"
    COMPANY_NAME "Mix Practice Studio"
    BUNDLE_ID "com.mixpractice.studio"
    VERSION 1.0.2
    ICON_BIG "${MPS_APP_ICON}"
    FILE_SHARING_ENABLED TRUE
    DOCUMENT_BROWSER_ENABLED FALSE
    DOCUMENT_EXTENSIONS wav aif aiff flac mp3 ogg mpsproj scn
    PLIST_TO_MERGE "
        <key>CFBundleVersion</key>
        <string>${MPS_BUILD_NUMBER}</string>
        <key>ITSAppUsesNonExemptEncryption</key>
        <false/>
        <key>LSApplicationCategoryType</key>
        <string>public.app-category.music</string>
        <key>UIFileSharingEnabled</key>
        <true/>
        <key>UIRequiresFullScreen</key>
        <true/>
        <key>LSSupportsOpeningDocumentsInPlace</key>
        <true/>
        <key>NSMicrophoneUsageDescription</key>
        <string>Mix Practice Studio requires microphone access for audio monitoring and recording.</string>
        <key>NSAppleMusicUsageDescription</key>
        <string>Mix Practice Studio requires access to your audio library to import audio tracks.</string>
        <key>NSLocalNetworkUsageDescription</key>
        <string>Mix Practice Studio uses the local network to communicate with Behringer X32 and M32 mixers via OSC.</string>
    "
)
target_sources(MixPracticeStudio PRIVATE ${MPS_COMMON_SOURCES})
target_compile_definitions(MixPracticeStudio PRIVATE
    MPS_PRO_VERSION=${MPS_MAIN_PRO_VERSION}
    JUCE_CORE_INCLUDE_JNI_HELPERS=1
    JUCE_USE_MP3AUDIOFORMAT=1
    JUCE_USE_FLAC=1
    JUCE_USE_OGGVORBIS=1
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_SILENCE_XCODE_15_LINKER_WARNING=1
    JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:MixPracticeStudio,JUCE_PROJECT_NAME>"
    JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:MixPracticeStudio,JUCE_VERSION>"
)
target_link_libraries(MixPracticeStudio PRIVATE ${MPS_COMMON_LIBRARIES})

if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    target_sources(MixPracticeStudio PRIVATE Source/Audio/IOSAudioImporter.mm)
    target_link_libraries(MixPracticeStudio PRIVATE "-framework UniformTypeIdentifiers")
elseif(APPLE AND MPS_APPLE_APPSTORE)
    set_target_properties(MixPracticeStudio PROPERTIES
        XCODE_ATTRIBUTE_CODE_SIGN_ENTITLEMENTS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/apple/MixPracticeStudio.macOS.entitlements"
        XCODE_ATTRIBUTE_ENABLE_HARDENED_RUNTIME "YES"
    )
endif()

# JUCE's Android Java bootstrap loads this library by its fixed name.
if(ANDROID)
    set_target_properties(MixPracticeStudio PROPERTIES OUTPUT_NAME juce_jni)
    set_target_properties(MixPracticeStudio PROPERTIES JUCE_VERSION "1.0.5")
    target_link_options(MixPracticeStudio PRIVATE "-Wl,-z,max-page-size=16384")
    # JUCE's Android Activity calls these native callbacks from onResume/onNewIntent.
    target_compile_definitions(MixPracticeStudio PRIVATE
        JUCE_PUSH_NOTIFICATIONS=1
        JUCE_PUSH_NOTIFICATIONS_ACTIVITY=\"com/rmsl/juce/JuceActivity\")
endif()

if(MSVC)
    target_compile_options(MixPracticeStudio PRIVATE /utf-8)
    set_property(TARGET MixPracticeStudio PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

#==============================================================================
# Pro GUI Application (Pro / Full Edition)
if(NOT ANDROID)
juce_add_gui_app(MixPracticeStudioPro
    PRODUCT_NAME "Mix Practice Studio Pro"
    COMPANY_NAME "Mix Practice Studio"
    BUNDLE_ID "com.mixpractice.studio.pro"
    VERSION 1.0.2
    ICON_BIG "${MPS_APP_ICON}"
    FILE_SHARING_ENABLED TRUE
    DOCUMENT_BROWSER_ENABLED FALSE
    DOCUMENT_EXTENSIONS wav aif aiff flac mp3 ogg mpsproj scn
    PLIST_TO_MERGE "
        <key>CFBundleVersion</key>
        <string>${MPS_BUILD_NUMBER}</string>
        <key>ITSAppUsesNonExemptEncryption</key>
        <false/>
        <key>LSApplicationCategoryType</key>
        <string>public.app-category.music</string>
        <key>UIFileSharingEnabled</key>
        <true/>
        <key>UIRequiresFullScreen</key>
        <true/>
        <key>LSSupportsOpeningDocumentsInPlace</key>
        <true/>
        <key>NSMicrophoneUsageDescription</key>
        <string>Mix Practice Studio requires microphone access for audio monitoring and recording.</string>
        <key>NSAppleMusicUsageDescription</key>
        <string>Mix Practice Studio requires access to your audio library to import audio tracks.</string>
        <key>NSLocalNetworkUsageDescription</key>
        <string>Mix Practice Studio uses the local network to communicate with Behringer X32 and M32 mixers via OSC.</string>
    "
)
target_sources(MixPracticeStudioPro PRIVATE ${MPS_COMMON_SOURCES})
target_compile_definitions(MixPracticeStudioPro PRIVATE
    MPS_PRO_VERSION=1
    JUCE_CORE_INCLUDE_JNI_HELPERS=1
    JUCE_USE_MP3AUDIOFORMAT=1
    JUCE_USE_FLAC=1
    JUCE_USE_OGGVORBIS=1
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_SILENCE_XCODE_15_LINKER_WARNING=1
    JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:MixPracticeStudioPro,JUCE_PROJECT_NAME>"
    JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:MixPracticeStudioPro,JUCE_VERSION>"
)
target_link_libraries(MixPracticeStudioPro PRIVATE ${MPS_COMMON_LIBRARIES})

if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    target_sources(MixPracticeStudioPro PRIVATE Source/Audio/IOSAudioImporter.mm)
    target_link_libraries(MixPracticeStudioPro PRIVATE "-framework UniformTypeIdentifiers")
elseif(APPLE AND MPS_APPLE_APPSTORE)
    set_target_properties(MixPracticeStudioPro PROPERTIES
        XCODE_ATTRIBUTE_CODE_SIGN_ENTITLEMENTS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/apple/MixPracticeStudio.macOS.entitlements"
        XCODE_ATTRIBUTE_ENABLE_HARDENED_RUNTIME "YES"
    )
endif()

if(MSVC)
    target_compile_options(MixPracticeStudioPro PRIVATE /utf-8)
    set_property(TARGET MixPracticeStudioPro PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
endif()

#==============================================================================
# Automated Core Unit Tests (Desktop Host Only)
if(NOT ANDROID AND NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
    add_executable(MixPracticeCoreTests
        Tests/CoreTests.cpp
        Tests/FxRegressionTests.cpp
        Source/Core/MixEngine.cpp
        Source/Core/EffectsDsp.cpp
        Source/Core/TimelineStreamer.cpp
        Source/Core/SincResampler.cpp
    )

    target_include_directories(MixPracticeCoreTests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Source
    )

    enable_testing()
    add_test(NAME CoreDspAndTransportTests COMMAND MixPracticeCoreTests)

    if(APPLE)
        add_executable(AppleAudioStagingTests
            Tests/AppleAudioStagingTests.mm
            Source/Audio/AppleAudioFileStaging.mm)
        target_compile_definitions(AppleAudioStagingTests PRIVATE JUCE_USE_CURL=0)
        target_link_libraries(AppleAudioStagingTests PRIVATE juce::juce_core)
        add_test(NAME AppleAudioDocumentImportTests COMMAND AppleAudioStagingTests)
    endif()

    add_executable(UiSnapshotTest
        Tests/UiSnapshotTest.cpp
        Source/Audio/AudioFileTrack.cpp
        Source/Audio/AudioEngine.cpp
        Source/Model/ProjectModel.cpp
        Source/Network/X32OscClient.cpp
        Source/Network/InstallTelemetry.cpp
        Source/Network/AdMobManager.cpp
        Source/UI/ConsoleLookAndFeel.cpp
        Source/UI/ConsoleDial.cpp
        Source/UI/TrapezoidPanIndicator.cpp
        Source/UI/TransferCurveGraph.cpp
        Source/UI/GainReductionMeter.cpp
        Source/UI/BankSelectorBar.cpp
        Source/UI/SignalFlowDiagram.cpp
        Source/UI/LedMeter.cpp
        Source/UI/InteractiveEqGraph.cpp
        Source/UI/ChannelStripComponent.cpp
        Source/UI/TimelineRangeComponent.cpp
        Source/UI/TransportBar.cpp
        Source/UI/HomeScreen.cpp
        Source/UI/DetailScreen.cpp
        Source/UI/EffectsScreen.cpp
        Source/UI/FxFaceplateComponent.cpp
        Source/UI/TracksScreen.cpp
        Source/UI/ScenesScreen.cpp
        Source/UI/SetupScreen.cpp
        Source/UI/MainComponent.cpp
        Source/UI/SponsorOverlay.cpp
        Source/Core/MixEngine.cpp
        Source/Core/EffectsDsp.cpp
        Source/Core/TimelineStreamer.cpp
        Source/Core/SincResampler.cpp
    )
    add_test(NAME AudioFilePlaybackTests COMMAND UiSnapshotTest --audio-playback-tests)
    target_compile_definitions(UiSnapshotTest PRIVATE
        JUCE_USE_MP3AUDIOFORMAT=1
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_APPLICATION_VERSION_STRING="1.0.2"
    )
    target_link_libraries(UiSnapshotTest PRIVATE
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    )
endif()
