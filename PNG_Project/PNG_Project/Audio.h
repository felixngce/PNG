#pragma once
/*!************************************************************************
\file   Audio.h
\author Yu XiaoTing, xiaoting.yu, 2301512
\para xiaoting.yu@digipen.edu
\date   01/11/2024

\brief
This file declares the audio.
it contains initialisation of audio, loading of audio files,
playing of audio files, changing the volume, as well as
terminating the files loaded.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
**************************************************************************/

#ifndef _AUDIO_H_
#define _AUDIO_H_

#include "fmod_studio.hpp"
#include "fmod.hpp"
#include <string>
#include <map>
#include <vector>
#include <math.h>
#include <iostream>
#include "fmod_errors.h"

#include "Factory.h"
#include "Assets.h"
#include "System.h"

namespace png {

	
	struct vector3 {
		float x, y, z;

		vector3(float x = 0.0f, float y = 0.0f, float z = 0.0f)
			: x(x), y(y), z(z) {}
	};

	class implementation {
	public:
		implementation();
		~implementation();

		void update();
		void pauseBGM();
		void unpauseBGM();

		FMOD::Studio::System* mpStudioSystem;
		//FMOD::System* mpSystem;

		int mnNextChannelId;

		using SoundMap = std::map<std::string, FMOD::Sound*>;
		using ChannelMap = std::map<int, FMOD::Channel*>;
		using ChannelGrp = std::map<std::string, FMOD::ChannelGroup*>;
		using EventMap = std::map<std::string, FMOD::Studio::EventInstance*>;
		using BankMap = std::map<std::string, FMOD::Studio::Bank*>;

		BankMap mBanks;
		EventMap mEvents;
		ChannelMap mChannels;
		ChannelGrp mChannelGrp;
		FMOD::ChannelGroup* mMasterGrp;
	};

	class audioSystemType : public baseSystemType{
	public:

		audioSystemType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : componentFactory{factoryRf}, assetsManager{ assetsManagerRf } {}
		void init()override;
		void update()override;
		void terminate()override;

		void playAudio(const std::string& audioName);
		void pauseBGM(std::string audioName);
		void unpauseBGM(std::string audioName);
		void pauseBGM();
		void stopBGM();
		static int errorCheck(FMOD_RESULT result); // function for checking the error


		//static bool loadSound(const std::string& strSoundName, bool b3d = true, bool bLooping = false, bool bStream = false);
		//static void unloadSound(const std::string& strSoundName);
		//static int playSound(const std::string& strSoundName, const vector3& vPos = { 0, 0, 0 }, float fVolumedB = 0.0f);
		// Unused ATM
		static int getChannelIdBySoundAsset(FMOD::Sound* assetSound);
		static void loadBank(const std::string& strBankName, FMOD_STUDIO_LOAD_BANK_FLAGS flags);
		static void loadEvent(const std::string& strEventName);
		static void playEvent(const std::string& strEventName);
		static void stopChannel(int nChannelId);

		static void pauseAllChannels();
		static void unpauseAllChannels();

		static void stopEvent(const std::string& strEventName, bool bImmediate = false);
		static void setChannel3dPosition(int nChannelId, const vector3& vPosition);
		static void setChannelVolume(int nChannelId, float fVolumedB, float fVolume);
		static bool isEventPlaying(const std::string& strEventName);


		static void changeBGM(std::string newBGM);
		static void addBGM(std::string newBGM);
		static void deleteBGM(int id);
		// volume
		static float dBToVolume(float db, float indVol);
		static float volumeTodB(float volume);
		static void adjustBGM(float vol);
		static void adjustMaster(float vol);
		static void adjustSFX(float vol);

		static float getBGM();
		static float getMaster();
		static float getSFX();
		static int getCurrBGMChannelId() { return currBGMChannelId; }

		static FMOD_VECTOR vectorToFmod(const vector3& vPosition);

		static bool audioSound;
	private:
		//FMOD::System* pSystem;
		inline static float bgmVolume; //BGM Master Volume
		inline static float sfxVolume; //SFX Master Volume
		inline static float masterVolume; // Master Volume

		inline static bool audioStopped;

		inline static int currBGMChannelId;

		// Can switch to vector if multiple BGMs need to be played at once
		inline static std::vector<std::string> selectedBGMName; //Selected BGM

		factoryType& componentFactory;
		assetsManagerType& assetsManager;

		
	};


}


#endif
