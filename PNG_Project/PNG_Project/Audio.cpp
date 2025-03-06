/*!************************************************************************
\file   Audio.cpp
\author Yu XiaoTing, xiaoting.yu, 2301512
\para xiaoting.yu@digipen.edu
\date   01/11/2024

\brief
This file defines the audio.
it contains initialisation of audio, loading of audio files,
playing of audio files, changing the volume, as well as 
terminating the files loaded.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
**************************************************************************/

#include "Audio.h"

#include <GLFW/glfw3.h>
#include <map>
#include <string>

#include "NewInputHandler.h"
#include "Assets.h"
#include "CurrentContext.h"

#define MAX_CHANNELS 32
#define AUDIO_PATH "../Extern/Assets/Audio/"


namespace png {
    // create an instance implementation*
    implementation* sgpImplementation = nullptr;


    bool audioSystemType::audioSound = false;
    FMOD::System* pSystem = nullptr;
    std::map<std::string, FMOD::Sound*> sounds;

    // constructor initialise whats in fmod system to allow the playing of sound
    implementation::implementation() : mpStudioSystem(nullptr), mMasterGrp{ nullptr }, mnNextChannelId(0) {
        // error check for if fmod calls are successful
        audioSystemType::errorCheck(FMOD::Studio::System::create(&mpStudioSystem));
        // initialising fmod with 32 channels
        audioSystemType::errorCheck(mpStudioSystem->initialize(MAX_CHANNELS, FMOD_STUDIO_INIT_LIVEUPDATE, FMOD_INIT_PROFILE_ENABLE, nullptr));
    }

    // destructor fmod to unload fmod system
    implementation::~implementation() {
        audioSystemType::errorCheck(mpStudioSystem->unloadAll());
        audioSystemType::errorCheck(mpStudioSystem->release());
    }


    /*
    update function :
    checks if a channel has stopped playing
    if stop playing, destroy the channel, and also update system

    */
    void implementation::update() {
        audioSystemType::errorCheck(mpStudioSystem->update());
    }

    void implementation::pauseBGM() {
        sgpImplementation->mChannelGrp["BGM"]->setPaused(true);
    }

    void implementation::unpauseBGM(){
        sgpImplementation->mChannelGrp["BGM"]->setPaused(false);
    }

    


    // initialise audio engine and fmod system
    void audioSystemType::init() {
      
        sgpImplementation = new implementation;

        bgmVolume = 1.f;
        sfxVolume = 1.f;
        masterVolume = 1.f;
        audioStopped = true;
        //selectedBGMName.push_back("MainBGM

        InputHandler::dispatcher.registerListener(typeid(InputEvents::KeyEvent), audioKeyPress);

        //Create Audio Grp (BGM/ SFX)
        FMOD::ChannelGroup* SFXGroup = nullptr;
        assetsManager.getFMODSystem()->createChannelGroup("SFX", &SFXGroup);
        sgpImplementation->mChannelGrp["SFX"] = SFXGroup;
        FMOD::ChannelGroup* BGMGroup = nullptr;
        assetsManager.getFMODSystem()->createChannelGroup("BGM", &BGMGroup);
        sgpImplementation->mChannelGrp["BGM"] = BGMGroup;
        
        //Add to master group
        assetsManager.getFMODSystem()->getMasterChannelGroup(&sgpImplementation->mMasterGrp);
        sgpImplementation->mMasterGrp->addGroup(SFXGroup);
        sgpImplementation->mMasterGrp->addGroup(BGMGroup);
        
        //Create audio
        //For each assets in BGM and SFX, Create audio Channel
        //For different type of group of audio, add to audio grp
        const std::unordered_map<std::string, audioType>& allAudio = assetsManager.getAllAssets<audioType>();
        std::for_each(allAudio.begin(), allAudio.end(), [&](const std::pair<std::string, audioType>& curAudio) {
            FMOD::Channel* newChannel = nullptr;
            const std::string groupType = (curAudio.second.type == audioType::soundType::BGM) ? "BGM" : "SFX";
            FMOD_RESULT result = assetsManager.getFMODSystem()->playSound(curAudio.second.sound, sgpImplementation->mChannelGrp[groupType], true, &newChannel);
            newChannel->setVolume(curAudio.second.volume);
            newChannel->setPaused(true);
            if (result == FMOD_OK && newChannel) {
                sgpImplementation->mChannels[sgpImplementation->mnNextChannelId++] = newChannel;
            }
            else {
                throw std::runtime_error("Failed to Create Channel" + curAudio.first);
            }
            });
    }
    void audioSystemType::playAudio(const std::string& audioName) {
        //Find the channel from the audio Name
        audioType& audioAsset = assetsManager.getAsset<audioType>(audioName);
        for (const std::pair<int, FMOD::Channel*>& curChannel : sgpImplementation->mChannels) {
            FMOD::Sound* currentSound = nullptr;
            curChannel.second->getCurrentSound(&currentSound);
            if (currentSound == audioAsset.sound){
                curChannel.second->setVolumeRamp(true);
                curChannel.second->setPosition(0, FMOD_TIMEUNIT_MS);
                curChannel.second->setMode(FMOD_LOOP_NORMAL); // Enables looping
                curChannel.second->setLoopCount(audioAsset.type == audioType::BGM ? -1 : 0); // Infinite loop for BGM, once for SFX
                curChannel.second->setPaused(false);
            }
        }
    }

    void audioSystemType::pauseBGM(std::string audioName){
        //sgpImplementation->pauseBGM();
        audioType& audioAsset = assetsManager.getAsset<audioType>(audioName);
        for (const std::pair<int, FMOD::Channel*>& curChannel : sgpImplementation->mChannels) {
            FMOD::Sound* currentSound = nullptr;
            curChannel.second->getCurrentSound(&currentSound);
            if (currentSound == audioAsset.sound) {
                curChannel.second->setPaused(true);
            }
        }
    }

    void audioSystemType::pauseBGM() {
        sgpImplementation->mChannelGrp["BGM"]->setPaused(true);
    }

    void audioSystemType::stopBGM() {
        //Ensure only setpause and reset all audio position at the first frame
        if (!audioStopped) {
            for (const std::pair<int, FMOD::Channel*>& curChannel : sgpImplementation->mChannels) {
                curChannel.second->setPosition(0, FMOD_TIMEUNIT_MS);
                curChannel.second->setPaused(true);
            }
            audioStopped = true;
        }
        
    }
    
    bool isSoundPlaying = false;
    bool isSubSoundPlaying = false;
    // update implemenation instance
  
    void audioSystemType::update() {
        currentContextType& currentContext = currentContextType::getInstance();
        
		if (currentContext.getSceneContext().currState() == testSceneStateType::kStop)
		{
            stopBGM();
			return;
		}
        else if (currentContext.getSceneContext().currState() == testSceneStateType::kPause) {
            pauseBGM();
            return;
        }
        if (sgpImplementation) {
            //update the audio stop flag
            if (audioStopped) {
                audioStopped = false;
            }
            sgpImplementation->unpauseBGM();
            sgpImplementation->update();
        }

    }
    int audioSystemType::getChannelIdBySoundAsset(FMOD::Sound* assetSound) {
        try {
            for (auto& [channelId, channel] : sgpImplementation->mChannels) {
                if (channel) {
                    bool isPlaying = false;
                    channel->isPlaying(&isPlaying);

                    FMOD::Sound* currentSound = nullptr;
                    channel->getCurrentSound(&currentSound);
                    if (isPlaying && currentSound) {
                        if (currentSound == assetSound) {
                            return channelId;
                        }
                    }
                }
            }
        }
        catch (const std::exception& ex) {
            std::cerr << "Error: Failed to get channel ID" << ex.what() << std::endl;
        }
        return 0;
    }
    // set vol and pos of sound
    // sets which channel to change and the changes needed
    void audioSystemType::setChannel3dPosition(int nChannelId, const vector3& vPosition)
    {
        auto it = sgpImplementation->mChannels.find(nChannelId);
        if (it == sgpImplementation->mChannels.end())
            return; // channel not found

        FMOD_VECTOR position = vectorToFmod(vPosition);
        audioSystemType::errorCheck(it->second->set3DAttributes(&position, nullptr));
    }

    // set volume of a channel
    void audioSystemType::setChannelVolume(int nChannelId, float fVolumedB, float fVolume)
    {
        //auto& audioAsset = assetsManager.getAsset<audioType>(audioName);
        auto it = sgpImplementation->mChannels.find(nChannelId);
        if (it == sgpImplementation->mChannels.end())
            return; // channel not found

        audioSystemType::errorCheck(it->second->setVolume(dBToVolume(fVolumedB, fVolume)));
    }

    // loading and playing events from bank
    // bank stores all the sound and information of each events

    // load bank from file
    void audioSystemType::loadBank(const std::string& strBankName, FMOD_STUDIO_LOAD_BANK_FLAGS flags) {
        auto it = sgpImplementation->mBanks.find(strBankName);
        if (it != sgpImplementation->mBanks.end())
            return; // bank already loaded

        FMOD::Studio::Bank* pBank = nullptr;
        audioSystemType::errorCheck(sgpImplementation->mpStudioSystem->loadBankFile(strBankName.c_str(), flags, &pBank));
        if (pBank) {
            sgpImplementation->mBanks[strBankName] = pBank;
        }
    }

    // load event from a bank
    void audioSystemType::loadEvent(const std::string& strEventName) {
        auto it = sgpImplementation->mEvents.find(strEventName);
        if (it != sgpImplementation->mEvents.end())
            return; // event already loaded

        FMOD::Studio::EventDescription* pEventDescription = nullptr;
        audioSystemType::errorCheck(sgpImplementation->mpStudioSystem->getEvent(strEventName.c_str(), &pEventDescription));
        if (pEventDescription) {
            FMOD::Studio::EventInstance* pEventInstance = nullptr;
            audioSystemType::errorCheck(pEventDescription->createInstance(&pEventInstance));
            if (pEventInstance) {
                sgpImplementation->mEvents[strEventName] = pEventInstance;
            }
        }
    }

    // play an event
    void audioSystemType::playEvent(const std::string& strEventName) {
        auto it = sgpImplementation->mEvents.find(strEventName);
        if (it == sgpImplementation->mEvents.end()) {
            loadEvent(strEventName);
            it = sgpImplementation->mEvents.find(strEventName);
            if (it == sgpImplementation->mEvents.end())
                return;
        }
        it->second->start();
    }

    // stop event, can stop immediately or fade out
    void audioSystemType::stopEvent(const std::string& strEventName, bool bImmediate) {
        auto it = sgpImplementation->mEvents.find(strEventName);
        if (it == sgpImplementation->mEvents.end())
            return; // event not found

        FMOD_STUDIO_STOP_MODE eMode;
        eMode = bImmediate ? FMOD_STUDIO_STOP_IMMEDIATE : FMOD_STUDIO_STOP_ALLOWFADEOUT;
        audioSystemType::errorCheck(it->second->stop(eMode));
    }

    // check for if an event is playing
    bool audioSystemType::isEventPlaying(const std::string& strEventName) {
        auto it = sgpImplementation->mEvents.find(strEventName);
        if (it == sgpImplementation->mEvents.end())
            return false; // event not found

        FMOD_STUDIO_PLAYBACK_STATE* state = NULL;
        if (it->second->getPlaybackState(state) == FMOD_STUDIO_PLAYBACK_PLAYING) {
            return true;
        }
        return false;
    }

    // Stops channels and clears the channel map
    void audioSystemType::stopChannel(int nChannelId) {
        auto it = sgpImplementation->mChannels.find(nChannelId);
        
        if (it != sgpImplementation->mChannels.end()) {
            audioSystemType::errorCheck(it->second->stop());
            sgpImplementation->mChannels.erase(it);
        }
    }
    
    // convert from linear volume to dBs
    // Maps a vector3 to an FMOD_VECTOR for 3D spatial positioning
    FMOD_VECTOR audioSystemType::vectorToFmod(const vector3& vPosition) {
        FMOD_VECTOR fVec;
        fVec.x = vPosition.x;
        fVec.y = vPosition.y;
        fVec.z = vPosition.z;
        return fVec;
    }

    // converts dB vol to linear volume for FMOD
    float audioSystemType::dBToVolume(float dB, float indVol)
    {
        std::cout << dB * indVol << std::endl;
        return dB * indVol;
    }

    // convert linear to dB
    float  audioSystemType::volumeTodB(float volume)
    {
        return 20.0f * log10f(volume);
    }
    // change Master BGM volume
    void audioSystemType::changeBGM(std::string newBGM) //change the bgm from singular 
    {
        
        /*auto it = sgpImplementation->mChannels.find(nChannelId);

        if (it != sgpImplementation->mChannels.end()) {
            audioSystemType::errorCheck(it->second->stop());
            sgpImplementation->mChannels.erase(it);
        }*/
        /*for (std::string a : selectedBGMName) {
            stopChannel(a);
        }*/
        /*for (int i = 0; i < MAX_CHANNELS; i++) {
            stopChannel(i);
        }*/
		sgpImplementation->pauseBGM();

        selectedBGMName.clear();
        selectedBGMName.push_back(newBGM);
    }

    void audioSystemType::addBGM(std::string newBGM) //add bgm to existing
    {
        selectedBGMName.push_back(newBGM);
    }
    void audioSystemType::deleteBGM(int id) //add bgm to existing
    {
        selectedBGMName.erase(selectedBGMName.begin()+id);
    }

    // change Master BGM volume
    void audioSystemType::adjustBGM(float volume)
    {
        sgpImplementation->mChannelGrp["BGM"]->setVolume(volume);
    }

    void audioSystemType::adjustMaster(float volume) {
        sgpImplementation->mMasterGrp->setVolume(volume);
    }

    // change master SFX volume
    void  audioSystemType::adjustSFX(float volume)
    {
        //sfxVolume = volume;
        sgpImplementation->mChannelGrp["SFX"]->setVolume(volume);
    }
    // 
    float audioSystemType::getBGM()
    {
        float bgmVolume;
        sgpImplementation->mChannelGrp["BGM"]->getVolume(&bgmVolume);
        return bgmVolume;
    }

    // change master SFX volume
    float audioSystemType::getMaster()
    {
        float masterVol;
        sgpImplementation->mMasterGrp->getVolume(&masterVol);
        return masterVol;
    }

    float audioSystemType::getSFX()
    {
        float sfxVolume;
        sgpImplementation->mChannelGrp["SFX"]->getVolume(&sfxVolume);
        return sfxVolume;
    }


    // FMOD error checking and logs them
    int audioSystemType::errorCheck(FMOD_RESULT result) {
        if (result != FMOD_OK) {
            //std::cout << "FMOD ERROR " << result << std::endl;
            std::cerr << "FMOD error! (" << result << ") " << FMOD_ErrorString(result) << std::endl;
            return -1;
        }
        return 0;
    }
    void audioSystemType::pauseAllChannels() {
        sgpImplementation->mMasterGrp->setPaused(true);
    }

    void audioSystemType::unpauseAllChannels() {
        sgpImplementation->mMasterGrp->setPaused(false);
    }



    // terminate
    void audioSystemType::terminate() {

		//unloadSound("../Extern/Assets/Audio/Meaning_BGM-1_Loop_A_120bpm.wav");
		//unloadSound("../Extern/Assets/Audio/Mini-Level-Starting-Breath_1.wav");
		//unloadSound("../Extern/Assets/Audio/Mini-Level-Starting-Breath_2.wav");
		//unloadSound("../Extern/Assets/Audio/Mini-Level-Starting-Breath_3.wav");
        if (pSystem) {
            pSystem->release();
            pSystem = nullptr;
        }
        delete sgpImplementation;
        sgpImplementation = nullptr;

        std::cout << "audio is terminated";

    }
    

    //void audioSystemType::soundKeyPress(const InputEvents::Event& event) {

    //    const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event);

    //    if (keyEvent.key == GLFW_KEY_5) {  // GLFW_KEY_5 should be the key code for the "5" key
    //        if (keyEvent.action == InputEvents::Action::PRESS) {  // Detect the "Press" action
    //            std::cout << "Key 5 was pressed!" << std::endl;
    //        }
    //    }

    //}

    /*void audioSystemType::processKeyEvents(const InputEvents::Event& event) {
        audioSystemType::soundKeyPress(event);
    }*/

}

