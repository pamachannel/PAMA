#include "PluginEditor.h"
using namespace juce;
PAMAVOXEditor::PAMAVOXEditor(PAMAVOXProcessor& p):AudioProcessorEditor(&p),processor(p){
 setResizable(true,true);setResizeLimits(520,360,1100,850);setSize(820,550);
 addAndMakeVisible(autoButton);autoButton.setColour(TextButton::buttonColourId,Colour::fromString("ffff7900"));autoButton.setColour(TextButton::textColourOffId,Colours::white);
 autoButton.onClick=[this]{processor.autoMix();};
 const char* ids[]={"input","hpf","threshold","ratio","attack","release","drive","delay","feedback","delayMix","reverbMix","room","ceiling","output","strength"};
 for(auto id:ids){auto* k=knobs.add(new Slider());k->setSliderStyle(Slider::RotaryHorizontalVerticalDrag);k->setTextBoxStyle(Slider::TextBoxBelow,false,76,20);k->setColour(Slider::rotarySliderFillColourId,Colour::fromString("ffff7900"));k->setColour(Slider::thumbColourId,Colours::white);addAndMakeVisible(k);
 auto* l=labels.add(new Label());l->setText(id,dontSendNotification);l->setJustificationType(Justification::centred);l->setColour(Label::textColourId,Colours::white);addAndMakeVisible(l);
 attachments.push_back(std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.state,id,*k));}
}
void PAMAVOXEditor::paint(Graphics& g){g.fillAll(Colour::fromString("ffff7900"));g.setColour(Colours::white);g.setFont(Font(34.0f,Font::bold));g.drawText("PAMA VOX",20,8,getWidth()-40,52,Justification::centredLeft);g.setFont(15);g.drawText("PAMA AUDIO ENGINE  |  PROTOTYPE 0.1",22,62,getWidth()-44,25,Justification::centredLeft);}
void PAMAVOXEditor::resized(){auto w=getWidth();autoButton.setBounds(w-235,18,215,52);int cols=jmax(3,w/155);int cell=w/cols;for(int i=0;i<knobs.size();++i){int x=(i%cols)*cell,y=115+(i/cols)*105;labels[i]->setBounds(x+5,y,cell-10,20);knobs[i]->setBounds(x+5,y+20,cell-10,80);}}
