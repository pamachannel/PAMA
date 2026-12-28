#pragma once
#include "PluginProcessor.h"
class PAMAVOXEditor final : public juce::AudioProcessorEditor {
public:
 explicit PAMAVOXEditor(PAMAVOXProcessor&);
 void paint(juce::Graphics&) override;
 void resized() override;
private:
 PAMAVOXProcessor& processor;
 juce::TextButton autoButton{"AI AUTO MIX (PRESET)"};
 juce::OwnedArray<juce::Slider> knobs;
 juce::OwnedArray<juce::Label> labels;
 std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PAMAVOXEditor)
};
