#include "PluginProcessor.h"
#include "PluginEditor.h"
using namespace juce;
AudioProcessorValueTreeState::ParameterLayout PAMAVOXProcessor::layout(){
 AudioProcessorValueTreeState::ParameterLayout l;
 auto add=[&](const char* id,const char* name,float lo,float hi,float def){l.add(std::make_unique<AudioParameterFloat>(ParameterID{id,1},name,NormalisableRange<float>(lo,hi),def));};
 add("input","Input dB",-24,24,0);add("output","Output dB",-24,12,0);
 add("hpf","High pass Hz",20,250,75);add("threshold","Comp threshold dB",-48,0,-18);
 add("ratio","Comp ratio",1,10,2.5f);add("attack","Attack ms",1,100,15);add("release","Release ms",20,500,120);
 add("delay","Delay ms",0,900,0);add("feedback","Delay feedback",0,0.8f,0.25f);add("delayMix","Delay mix",0,0.5f,0);
 add("reverbMix","Reverb mix",0,0.6f,0.08f);add("room","Room size",0,1,0.35f);
 add("drive","Warmth",0,1,0);add("ceiling","Ceiling",0.5f,1,0.95f);
 add("strength","AI strength",0,100,50);
 l.add(std::make_unique<AudioParameterBool>(ParameterID{"bypass",1},"Bypass",false));
 return l;
}
PAMAVOXProcessor::PAMAVOXProcessor():AudioProcessor(BusesProperties().withInput("Input",AudioChannelSet::stereo(),true).withOutput("Output",AudioChannelSet::stereo(),true)),state(*this,&undo,"PAMAVOX",layout()){}
bool PAMAVOXProcessor::isBusesLayoutSupported(const BusesLayout& b) const {auto i=b.getMainInputChannelSet();return (i==AudioChannelSet::mono()||i==AudioChannelSet::stereo())&&b.getMainOutputChannelSet()==i;}
void PAMAVOXProcessor::prepareToPlay(double sr,int block){sampleRateHz=sr;
 dsp::ProcessSpec spec{sr,(uint32)jmax(1,block),(uint32)getTotalNumOutputChannels()};
 comp.prepare(spec);comp.reset();reverb.prepare(spec);reverb.reset();
 delay.prepare({sr,(uint32)jmax(1,block),2});delay.reset();
 hpCoefficients=dsp::IIR::Coefficients<float>::makeHighPass(sr,75.0f);lastHpf=-1.0f;
 for(auto& f:hp){f.prepare({sr,(uint32)jmax(1,block),1});f.reset();f.coefficients=hpCoefficients;}
 inputGain.reset(sr,0.02);outputGain.reset(sr,0.02);
}
void PAMAVOXProcessor::processBlock(AudioBuffer<float>& b,MidiBuffer&){ScopedNoDenormals no;
 if(*state.getRawParameterValue("bypass")>0.5f)return;
 const int n=b.getNumSamples(),channels=jmin(2,b.getNumChannels());
 if(channels==0)return;
 auto value=[&](const char* id){return state.getRawParameterValue(id)->load();};
 inputGain.setTargetValue(Decibels::decibelsToGain(value("input")));
 outputGain.setTargetValue(Decibels::decibelsToGain(value("output")));
 for(int j=0;j<n;++j){float g=inputGain.getNextValue();for(int c=0;c<channels;++c)b.getWritePointer(c)[j]*=g;}
 const float cutoff=value("hpf");
 if(cutoff!=lastHpf){auto coefficients=dsp::IIR::Coefficients<float>::makeHighPass(sampleRateHz,cutoff);*hpCoefficients=*coefficients;lastHpf=cutoff;}
 for(int c=0;c<channels;++c){dsp::AudioBlock<float> allChannels(b);auto cb=allChannels.getSingleChannelBlock((size_t)c);dsp::ProcessContextReplacing<float> ctx(cb);hp[c].process(ctx);}
 comp.setThreshold(value("threshold"));comp.setRatio(value("ratio"));comp.setAttack(value("attack"));comp.setRelease(value("release"));
 dsp::AudioBlock<float> block(b);dsp::ProcessContextReplacing<float> context(block);comp.process(context);
 const float dm=value("delayMix"),fb=value("feedback");delay.setDelay(jlimit(1.0f,191999.0f,value("delay")*(float)sampleRateHz/1000.0f));
 for(int j=0;j<n;++j)for(int c=0;c<channels;++c){float x=b.getSample(c,j);float d=delay.popSample(c);delay.pushSample(c,x+d*fb);b.setSample(c,j,x*(1-dm)+d*dm);}
 dsp::Reverb::Parameters rp;rp.roomSize=value("room");rp.wetLevel=value("reverbMix");rp.dryLevel=1-rp.wetLevel;rp.width=1;reverb.setParameters(rp);reverb.process(context);
 float drive=value("drive");float ceiling=value("ceiling");
 for(int j=0;j<n;++j){float g=outputGain.getNextValue();for(int c=0;c<channels;++c){float x=b.getSample(c,j);if(drive>0)x=std::tanh(x*(1+drive*3))/std::tanh(1+drive*3);x*=g;b.setSample(c,j,jlimit(-ceiling,ceiling,x));}}
}
void PAMAVOXProcessor::autoMix(){
 // Preset heuristique, pas une analyse du signal : ne pas confondre avec une IA mesurée.
 auto set=[&](const char* id,float v){if(auto* p=state.getParameter(id))p->setValueNotifyingHost(p->convertTo0to1(v));};
 float s=state.getRawParameterValue("strength")->load()/100.0f;
 set("hpf",75+20*s);set("threshold",-12-12*s);set("ratio",1.5f+2*s);set("reverbMix",0.04f+0.08f*s);
}
AudioProcessorEditor* PAMAVOXProcessor::createEditor(){return new PAMAVOXEditor(*this);}
void PAMAVOXProcessor::getStateInformation(MemoryBlock& m){auto xml=state.copyState().createXml();copyXmlToBinary(*xml,m);}
void PAMAVOXProcessor::setStateInformation(const void* data,int size){auto xml=getXmlFromBinary(data,size);if(xml&&xml->hasTagName(state.state.getType().toString()))state.replaceState(ValueTree::fromXml(*xml));}
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new PAMAVOXProcessor();}
