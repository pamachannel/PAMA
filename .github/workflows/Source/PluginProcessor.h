#pragma once
#include <JuceHeader.h>
class PAMAVOXProcessor final : public juce::AudioProcessor {
public:
 PAMAVOXProcessor();
 void prepareToPlay(double,int) override;
 void releaseResources() override {}
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
 juce::AudioProcessorEditor* createEditor() override;
 bool hasEditor() const override { return true; }
 const juce::String getName() const override { return "PAMA VOX"; }
 bool acceptsMidi() const override { return false; }
 bool producesMidi() const override { return false; }
 bool isMidiEffect() const override { return false; }
 double getTailLengthSeconds() const override { return 2.0; }
 int getNumPrograms() override { return 1; }
 int getCurrentProgram() override { return 0; }
 void setCurrentProgram(int) override {}
 const juce::String getProgramName(int) override { return {}; }
 void changeProgramName(int,const juce::String&) override {}
 bool isBusesLayoutSupported(const BusesLayout&) const override;
 void getStateInformation(juce::MemoryBlock&) override;
 void setStateInformation(const void*,int) override;
 juce::AudioProcessorValueTreeState state;
 juce::UndoManager undo;
 static juce::AudioProcessorValueTreeState::ParameterLayout layout();
 void autoMix();
private:
 juce::dsp::IIR::Filter<float> hp[2];
 juce::dsp::Compressor<float> comp;
 juce::dsp::Reverb reverb;
 juce::dsp::DelayLine<float,juce::dsp::DelayLineInterpolationTypes::Linear> delay { 192000 };
 juce::dsp::IIR::Coefficients<float>::Ptr hpCoefficients;
 float lastHpf = -1.0f;
 juce::SmoothedValue<float,juce::ValueSmoothingTypes::Linear> inputGain,outputGain;
 double sampleRateHz=44100.0;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PAMAVOXProcessor)
};
