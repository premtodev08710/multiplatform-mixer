// Mix Practice Studio - Audio Device & Hardware Setup Screen
#pragma once

#include "../Audio/AudioEngine.h"
#include "../Network/X32OscClient.h"
#include "ConsoleLookAndFeel.h"
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>

namespace mps
{

class SetupScreen : public juce::Component,
                    public juce::Button::Listener,
                    private juce::Timer
{
public:
    SetupScreen (AudioEngine& engine, X32OscClient& oscClient);
    ~SetupScreen() override;

    void paint (juce::Graphics& g) override;
    void resized() override;

    void buttonClicked (juce::Button* button) override;

    std::function<void()> onBack;
    std::function<void()> onLicenseChanged;

private:
    juce::TextButton backButton { juce::String::fromUTF8 ("< กลับมิกเซอร์") };
    void timerCallback() override;

    AudioEngine& engine;
    X32OscClient& oscClient;

    // JUCE Audio Device Selector Component (CoreAudio output selector, buffer, sample rate)
    std::unique_ptr<juce::AudioDeviceSelectorComponent> deviceSelector;

    juce::Label titleLabel;
    juce::Label statusLabel;
    juce::TextButton useSpeakersButton { juce::String::fromUTF8 ("ใช้ลำโพง MacBook") };
    juce::TextButton useHeadphonesButton { juce::String::fromUTF8 ("ใช้หูฟัง") };

    // Sample Rate Quick Selector
    juce::Label sampleRateLabel;
    juce::TextButton sr44100Button { "44.1 kHz" };
    juce::TextButton sr48000Button { "48.0 kHz" };
    juce::TextButton sr96000Button { "96.0 kHz" };
    void refreshSampleRateButtons();

    // Behringer X32 OSC Hardware Remote Network Panel
    juce::Label x32TitleLabel;
    juce::Label x32IpLabel;
    juce::TextEditor x32IpEditor;
    juce::Label x32PortLabel;
    juce::TextEditor x32PortEditor;
    juce::TextButton x32ConnectButton { juce::String::fromUTF8 ("เชื่อมต่อ X32") };
    juce::TextButton x32AutoDiscoverButton { juce::String::fromUTF8 ("ค้นหาอัตโนมัติ") };
    juce::Label x32StatusLabel;

    // Pro License & Billing Panel
    juce::Label licenseTitleLabel;
    juce::Label licenseStatusLabel;
    juce::Label licenseKeyLabel;
    juce::TextEditor licenseKeyEditor;
    juce::TextButton activateKeyButton;
    juce::TextButton buyKeyButton;
    juce::TextButton restorePurchaseButton;
    void refreshLicenseStatus();
};

} // namespace mps
