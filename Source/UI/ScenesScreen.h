// Mix Practice Studio - Scene Snapshots and Project Management Screen
#pragma once

#include "../Audio/AudioEngine.h"
#include "../Model/ProjectModel.h"
#include <juce_gui_basics/juce_gui_basics.h>

namespace mps
{

class ScenesScreen : public juce::Component,
                     public juce::Button::Listener,
                     public juce::ListBoxModel
{
public:
    ScenesScreen (AudioEngine& engine, ProjectModel& project);
    ~ScenesScreen() override = default;

    void paint (juce::Graphics& g) override;
    void resized() override;

    void buttonClicked (juce::Button* button) override;

    // ListBoxModel
    int getNumRows() override;
    void paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;
    void selectedRowsChanged (int lastRowSelected) override;

    std::function<void()> onBack;

private:
    juce::TextButton backButton { "< Mixer" };
    AudioEngine& engine;
    ProjectModel& project;

    juce::TextButton newSceneButton { juce::String::fromUTF8 ("+ สร้างซีนใหม่ (CREATE NEW SCENE)") };
    juce::TextButton saveProjectButton { "SAVE PROJECT FILE" };
    juce::TextButton loadProjectButton { "LOAD PROJECT FILE" };
    juce::ToggleButton copyAudioToggle { "Copy audio into project folder" };

    juce::TextButton captureSceneButton { juce::String::fromUTF8 ("บันทึกซีนลงเครื่อง (SAVE SCENE)") };
    juce::TextButton recallSceneButton { juce::String::fromUTF8 ("เปิดซีนเดิม (RECALL SCENE)") };
    juce::TextButton deleteSceneButton { juce::String::fromUTF8 ("ลบซีน (DELETE)") };
    juce::TextButton importScnButton { "IMPORT X32 SCENE (.SCN)" };
    juce::TextEditor sceneNameEditor;
    juce::ListBox sceneList;

    struct StoredScene { juce::String name; juce::var data; };
    std::vector<StoredScene> scenes;
    int selectedSceneIndex = -1;

    void persistScenes();
    void loadPersistedScenes();

    std::unique_ptr<juce::FileChooser> fileChooser;
};

} // namespace mps
