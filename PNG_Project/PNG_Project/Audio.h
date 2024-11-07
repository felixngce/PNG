// audio.h

#pragma once

// system manager add init terminate update
// refer system.h there

// refer to redering for implementation

#ifndef _AUDIO_H_
#define _AUDIO_H_

#include "fmod_studio.hpp"
#include "fmod.hpp"
#include <string>
#include <map>
#include <vector>
#include <math.h>
#include <iostream>


namespace png {

	/*struct vector3 {
		float x, y, z;
	};*/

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

		FMOD::Studio::System* mpStudioSystem;
		FMOD::System* mpSystem;

		int mnNextChannelId;

		using SoundMap = std::map<std::string, FMOD::Sound*>;
		using ChannelMap = std::map<int, FMOD::Channel*>;
		using EventMap = std::map<std::string, FMOD::Studio::EventInstance*>;
		using BankMap = std::map<std::string, FMOD::Studio::Bank*>;

		BankMap mBanks;
		EventMap mEvents;
		SoundMap mSounds;
		ChannelMap mChannels;
	};

	class audioEngine {
	public:
		static void init();
		static void update();
		static void terminate();

		static int errorCheck(FMOD_RESULT result); // function for checking the error

		static void loadBank(const std::string& strBankName, FMOD_STUDIO_LOAD_BANK_FLAGS flags);
		static void loadEvent(const std::string& strEventName);
		static bool loadSound(const std::string& strSoundName, bool b3d = true, bool bLooping = false, bool bStream = false);
		static void unloadSound(const std::string& strSoundName);
		static int playSound(const std::string& strSoundName, const vector3& vPos = { 0, 0, 0 }, float fVolumedB = 0.0f);
		static void playEvent(const std::string& strEventName);
		//void playsound(FMOD::Sound* sound)
		//static void soundKeyPress(const InputEvents::Event& event);
		//static void processKeyEvents(const InputEvents::Event& event);
		static void stopChannel(int nChannelId);
		static void stopEvent(const std::string& strEventName, bool bImmediate = false);
		static void setChannel3dPosition(int nChannelId, const vector3& vPosition);
		static void setChannelVolume(int nChannelId, float fVolumedB);
		static bool isEventPlaying(const std::string& strEventName);

		// volume
		static float dBToVolume(float db);
		static float volumeTodB(float volume);

		static FMOD_VECTOR vectorToFmod(const vector3& vPosition);

		static bool audioSound;

	private:
		//FMOD::System* pSystem;

	};


}


#endif
