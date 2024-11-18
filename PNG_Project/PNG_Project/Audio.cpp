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

#define AUDIO_PATH "../Extern/Assets/Audio/"


namespace png {

    bool audioSystemType::audioSound = false;
    FMOD::System* pSystem = nullptr;
    std::map<std::string, FMOD::Sound*> sounds;

    // constructor initialise whats in fmod system to allow the playing of sound
    implementation::implementation() : mpStudioSystem(nullptr), mnNextChannelId(0) {
        // error check for if fmod calls are successful
        audioSystemType::errorCheck(FMOD::Studio::System::create(&mpStudioSystem));
        // initialising fmod with 32 channels
        audioSystemType::errorCheck(mpStudioSystem->initialize(32, FMOD_STUDIO_INIT_LIVEUPDATE, FMOD_INIT_PROFILE_ENABLE, nullptr));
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
        std::vector<ChannelMap::iterator> stoppedChannels;
        for (auto it = mChannels.begin(); it != mChannels.end(); ++it) {
            bool isPlaying = false;
            it->second->isPlaying(&isPlaying);
            if (!isPlaying) {
                stoppedChannels.push_back(it);
            }
        }

        // remove stopped channel from the channel map
        for (auto& it : stoppedChannels)
        {
            mChannels.erase(it);
        }
        // update fmod studio system
        audioSystemType::errorCheck(mpStudioSystem->update());
    }

    // create an instance implementation*
    implementation* sgpImplementation = nullptr;


    // initialise audio engine and fmod system
    void audioSystemType::init() {
      
        sgpImplementation = new implementation;
        implementation tempimplementation{};

        

        //FMOD_RESULT result;
        //result = FMOD::System_Create(&pSystem);
        //
        //if (result != FMOD_OK) {
        //    std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
        //    exit(-1);
        //}

        //result = pSystem->init(32, FMOD_INIT_NORMAL, nullptr);
        //if (result != FMOD_OK) {
        //    std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
        //    exit(-1);
        //}

        InputHandler::dispatcher.registerListener(typeid(InputEvents::KeyEvent), audioKeyPress);
        //auto texMap = assetsManager.getAllAssets<audioType>();
		//for (auto& [key, value] : texMap) {
  //          FMOD::Channel* mainChannel = nullptr;

  //          sgpImplementation->mChannels[key] = nullptr;
		//	if (value.sound) {
		//		std::cout << "audio is loaded" << std::endl;
		//	}
		//}

        // music loading
        //loadSound("../Extern/Assets/Audio/BGM/Meaning_BGM-1_Loop_A_120bpm.wav", /*3D=*/false, /*Looping=*/FMOD_LOOP_NORMAL, /*Streaming=*/false);
        //// sfx loading
        //loadSound("../Extern/Assets/Audio/SFX/Mini-Level-Starting-Breath_1.wav", /*3D=*/false, /*Looping=*/false, /*Streaming=*/false);
        //loadSound("../Extern/Assets/Audio/SFX/Mini-Level-Starting-Breath_2.wav", /*3D=*/false, /*Looping=*/false, /*Streaming=*/false);
        //loadSound("../Extern/Assets/Audio/SFX/Mini-Level-Starting-Breath_3.wav", /*3D=*/false, /*Looping=*/false, /*Streaming=*/false);

        ////std::cout << "audio is loaded";

        //if (!audioSystemType::loadSound("../Extern/Assets/Audio/BGM/Meaning_BGM-1_Loop_A_120bpm.wav", /*3D=*/false, /*Looping=*/false, /*Streaming=*/false)) {
        //    std::cerr << "failed to load sound " << std::endl;
        //    exit (-1);
        //}
        //else {
        //    std::cout << "loading sound" << std::endl;
        //}
    }
    void audioSystemType::playAudio(const std::string& audioName) {
        // Fetch the audio asset from assetsManager
        try {
            auto& audioAsset = assetsManager.getAsset<audioType>(audioName);
            // Check if this audio is already playing
            if (audioAsset.type == audioAsset.BGM) {
                for (auto& [channelId, channel] : sgpImplementation->mChannels) {
                    if (channel) {
                        bool isPlaying = false;
                        channel->isPlaying(&isPlaying);

                        FMOD::Sound* currentSound = nullptr;
                        channel->getCurrentSound(&currentSound);

                        if (isPlaying && currentSound == audioAsset.sound) {
                            return; // Avoid playing the same sound again
                        }
                    }
                }
            }
            // Play the sound using FMOD
            FMOD::Channel* channel = nullptr;
            FMOD_RESULT result = assetsManager.getFMODSystem()->playSound(
                audioAsset.sound,
                nullptr,
                false,
                &channel
            );

            if (result != FMOD_OK) {
                std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << " while playing: " << audioName << std::endl;
                return;
            }

            // Configure channel settings
            if (channel) {
				float masterVolume = audioType::BGM ? bgmVolume : sfxVolume;
				std::cout << "Playing audio '" << audioName << "' with volume " << masterVolume * audioAsset.volume << std::endl;
				channel->setVolume(masterVolume * audioAsset.volume); // Volume range: 0.0f to 1.0f
                channel->setMode(FMOD_LOOP_NORMAL); // Enables looping
                channel->setLoopCount(audioAsset.type == audioType::BGM ? -1 : 0); // Infinite loop for BGM, once for SFX
                sgpImplementation->mChannels[sgpImplementation->mnNextChannelId++] = channel;
            }
        }
        catch (const std::exception& ex) {
            std::cerr << "Error: Failed to play audio '" << audioName << "'. " << ex.what() << std::endl;
        }
    }

    bool isSoundPlaying = false;
    bool isSubSoundPlaying = false;
    // update implemenation instance

    void audioSystemType::update() {
        if (sgpImplementation) {
            sgpImplementation->update();

            if (!selectedBGMName.empty()) {
                playAudio(selectedBGMName);
            //    FMOD::Channel* mainChannel = nullptr;

            //    if (!isSoundPlaying) {

            //    FMOD_RESULT result = assetsManager.getFMODSystem()->playSound(
            //        assetsManager.getAsset<audioType>(selectedBGMName).sound,
            //        //sgpImplementation->mSounds[R"(../Extern/Assets/Audio/BGM/Meaning_BGM-1_Loop_A_120bpm.wav)"],
            //        nullptr,
            //        false,
            //        &mainChannel);
            //    if (result != FMOD_OK) {
            //        std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
            //    }
            //    else if (mainChannel) {
            //        mainChannel->setVolume(0.2f); // Volume range: 0.0f to 1.0f
            //        mainChannel->setMode(FMOD_LOOP_NORMAL); // Enables looping
            //        mainChannel->setLoopCount(-1); // 0 = infinite loop
            //        mainChannel->isPlaying(&isSoundPlaying);
            //    }
            //    assetsManager.getFMODSystem()->update();

            //}
            //else {
            //    if (mainChannel) {
            //        mainChannel->isPlaying(&isSoundPlaying);
            //    }
            //}
            }


            //std::cout << "audio is updating" << std::endl;
            //vector3 soundPosition(10.0f, 5.0f, 0.0f); // Set the position in 3D space
            //float volume = -10.0f;
            //FMOD::Channel* mainChannel = nullptr;
            //if (!isSoundPlaying) {
            //    FMOD_RESULT result = assetsManager.getFMODSystem()->playSound(
            //        assetsManager.getAsset<audioType>("Meaning_BGM-1_Loop_A_120bpm").sound,
            //        //sgpImplementation->mSounds[R"(../Extern/Assets/Audio/BGM/Meaning_BGM-1_Loop_A_120bpm.wav)"],
            //        nullptr,
            //        false,
            //        &mainChannel);
            //    if (result != FMOD_OK) {
            //        std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
            //    }
            //    else if (mainChannel) {
            //        mainChannel->setVolume(0.2f); // Volume range: 0.0f to 1.0f
            //        mainChannel->setMode(FMOD_LOOP_NORMAL); // Enables looping
            //        mainChannel->setLoopCount(-1); // 0 = infinite loop
            //        mainChannel->isPlaying(&isSoundPlaying);
            //    }
            //    assetsManager.getFMODSystem()->update();

            //}
            //else {
            //    if (mainChannel) {
            //        mainChannel->isPlaying(&isSoundPlaying);
            //    }
            //}

            /*          
            Ideally whenever we want to play a sound, we send an event with the sound name to audio system.
			Audio system will then call playAudio so there's no file path hardcode in here.
            */
            if (InputHandler::audio5) {
                InputHandler::audio7 = false;
                InputHandler::audio6 = false;
				playAudio("Mini-Level-Starting-Breath_1");
                //FMOD::Channel* breath1Channel = nullptr;
                //    FMOD_RESULT result = assetsManager.getFMODSystem()->playSound(
                //        assetsManager.getAsset<audioType>("Mini-Level-Starting-Breath_1").sound,
                //        nullptr,
                //        false,
                //        &breath1Channel);
                //    if (result != FMOD_OK) {
                //        std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
                //    }
                //    else{
                //        breath1Channel->setVolume(0.5f); // Volume range: 0.0f to 1.0f
                //    }
					InputHandler::audio5 = false;
            }
            
            if (InputHandler::audio6) {
                InputHandler::audio5 = false;
                InputHandler::audio7 = false;
				playAudio("Mini-Level-Starting-Breath_2");
                //FMOD::Channel* breath1Channel = nullptr;
                //FMOD_RESULT result = assetsManager.getFMODSystem()->playSound(
                //    assetsManager.getAsset<audioType>("Mini-Level-Starting-Breath_2").sound,
                //    nullptr,
                //    false,
                //    &breath1Channel);
                //if (result != FMOD_OK) {
                //    std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
                //}
                //else {
                //    breath1Channel->setVolume(0.5f); // Volume range: 0.0f to 1.0f
                //}
                InputHandler::audio6 = false;

            }
            if (InputHandler::audio7) {
                InputHandler::audio5 = false;
                InputHandler::audio6 = false;

                playAudio("Mini-Level-Starting-Breath_3");

                //FMOD::Channel* breath1Channel = nullptr;
                //FMOD_RESULT result = assetsManager.getFMODSystem()->playSound(
                //    assetsManager.getAsset<audioType>("Mini-Level-Starting-Breath_3").sound,
                //    nullptr,
                //    false,
                //    &breath1Channel);
                //if (result != FMOD_OK) {
                //    std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
                //}
                //else {
                //    breath1Channel->setVolume(0.5f); // Volume range: 0.0f to 1.0f
                //}
                InputHandler::audio7 = false;

            }
        }

    }

    // load sound and store in soundmap
  //  bool audioSystemType::loadSound(const std::string& strSoundName, bool b3d, bool bLooping, bool bStream)
  //  {
  //      // check if audio is loaded already
  //      //if (sgpImplementation->mSounds.find(strSoundName) != sgpImplementation->mSounds.end()) {
  //      //    std::cout << " my sound loaded";
  //      //    return true; // sound loaded
  //      //}

  //      // configure fmod mode based on the provided parameters
  //      FMOD_MODE mode = FMOD_DEFAULT;
  //      mode |= b3d ? FMOD_3D : FMOD_2D;
  //      mode |= bLooping ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;
  //      mode |= bStream ? FMOD_CREATESTREAM : FMOD_CREATECOMPRESSEDSAMPLE;

  //      // load audio into fmod
  //      /*FMOD::Sound* pSound = nullptr;
  //      audioSystemType::errorCheck(sgpImplementation->mpSystem->createSound(strSoundName.c_str(), mode, nullptr, &pSound));
  //      if (pSound) {
  //          sgpImplementation->mSounds[strSoundName] = pSound;
  //      }*/

  //      // Load the audio into FMOD
  ////      FMOD::Sound* pSound = nullptr;
  ////      FMOD_RESULT result = assetsManager.getFMODSystem()->createSound(strSoundName.c_str(), FMOD_DEFAULT, nullptr, &pSound);
		////std::cout << strSoundName << std::endl;
  ////      if (audioSystemType::errorCheck(result) != 0 || !pSound) {
  ////          std::cerr << "Failed to load sound: " << strSoundName << std::endl;
  ////          return false; // Failed to load
  ////      }

  ////      // Store in the sound map
  ////      sgpImplementation->mSounds[strSoundName] = pSound;
  ////      std::cout << "Sound loaded successfully: " << strSoundName << std::endl;
  ////      return true;

  //      
  //  }

    // unload sound
    //void audioSystemType::unloadSound(const std::string& strSoundName)
    //{
        //auto it = sgpImplementation->mSounds.find(strSoundName);
        //if (it == sgpImplementation->mSounds.end())
        //    return; // sound not found

        //audioSystemType::errorCheck(it->second->release());
        //sgpImplementation->mSounds.erase(it);
        //std::cout << "call unloaded";
    //}

    // playsound
    /*
    crete a channel to put the sound
    pausesound
    set sound properties

    this function plays a sound and returns the channel ID
    */
    //int audioSystemType::playSound(const std::string& strSoundName, const vector3& vPos, float fVolumedB)
    //{

        //FMOD_RESULT result;
        //FMOD::System* pSystem = nullptr;

        //result = FMOD::System_Create(&pSystem);
        //Create pointer to Fmod system


        //int nChannelId = sgpImplementation->mnNextChannelId++;
        //auto it = sgpImplementation->mSounds.find(strSoundName);

        //if (it == sgpImplementation->mSounds.end())
        //{
        //    //loadSound(strSoundName);
        //    it = sgpImplementation->mSounds.find(strSoundName);
        //    if (it == sgpImplementation->mSounds.end())
        //    {
        //        return nChannelId; // sound not found
        //        std::cout << "sound not found";
        //    }
        //}

        //FMOD::Channel* pChannel = nullptr;
        //audioSystemType::errorCheck(sgpImplementation->mpSystem->playSound(it->second, nullptr, true, &pChannel));
       /* if (pChannel)
        {
            FMOD_MODE currMode;
            it->second->getMode(&currMode);
            if (currMode & FMOD_3D) {
                FMOD_VECTOR position = vectorToFmod(vPos);
                audioSystemType::errorCheck(pChannel->set3DAttributes(&position, nullptr));
            }
            audioSystemType::errorCheck(pChannel->setVolume(dBToVolume(fVolumedB)));
            audioSystemType::errorCheck(pChannel->setPaused(false));
            sgpImplementation->mChannels[nChannelId] = pChannel;
        }

        if (pChannel) {
            std::cout << "Sound is playing on channel!" << std::endl;
        }
        else {
            std::cout << "Failed to create channel" << std::endl;
        }

        return nChannelId;*/

        



    //}

    /*void playsound(FMOD::Sound* sound) {
        FMOD::Channel* pChannel = nullptr;
        FMOD_RESULT result = pSystem->playSound(sound, nullptr, false, &pChannel);
        if (result != FMOD_OK) {
            std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl;
        }
    }*/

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
    void audioSystemType::setChannelVolume(int nChannelId, float fVolumedB)
    {
        auto it = sgpImplementation->mChannels.find(nChannelId);
        if (it == sgpImplementation->mChannels.end())
            return; // channel not found

        audioSystemType::errorCheck(it->second->setVolume(dBToVolume(fVolumedB)));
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

    // stop a specific channel
    /*void audioSystemType::stopChannel(int nChannelId) {
        auto it = sgpImplementation->mChannels.find(nChannelId);
        if (it != sgpImplementation->mChannels.end()) {
            audioSystemType::errorCheck(it->second->stop());
            sgpImplementation->mChannels.erase(it);
        }
    }*/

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
    float audioSystemType::dBToVolume(float dB)
    {
        return powf(10.0f, 0.05f * dB);
    }

    // convert linear to dB
    float  audioSystemType::volumeTodB(float volume)
    {
        return 20.0f * log10f(volume);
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

