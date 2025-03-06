using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public static class audioType{
        /*
		\brief
			Play the BGM
		\param audioName
			std::string, BGM name (without extension)
		*/
        public static void playBGM(string audioName)
        {
            currentBGM = audioName;
            internalCall.playBGM(audioName);
        }
        /*
		\brief
			Stop all BGM
		*/
        public static void stopBGM()
        {
            internalCall.stopBGM(currentBGM);
        }
        /*
		\brief
			Play the SFX
		\param audioName
			std::string, SFX name (without extension)
		*/
        public static void playSFX(string audioName)
        {
            internalCall.playSFX(audioName);
        }
        public static void stopSFX(string audioName)
        {
            internalCall.stopSFX(audioName);
        }
        /*
		\brief
			set the BGM volume
		\param audioName
			std::string, BGM name (without extension)
		\param volume
			double, volume (range from 0 smallest to 1 largest)
		*/
        public static void setBGMVol(double volume)
        {
            internalCall.setBGMVol(currentBGM, volume);
        }
        /*
		\brief
			get the BGM volume
		\return 
			double, volume (range from 0 smallest to 1 largest)
		*/
        public static double getBGMVol()
        {
            return internalCall.getBGMVol();
        }
        /*
		\brief
			set the SFX volume
		\param volume
			double, volume (range from 0 smallest to 1 largest)
		*/
        public static void setSFXVol(double volume)
        {
            internalCall.setSFXVol(volume);
        }
        /*
		\brief
			get the SFX volume
		\return
			double, volume (range from 0 smallest to 1 largest)
		*/
        public static double getSFXVol()
        {
            return internalCall.getSFXVol();
        }

        private static string currentBGM;
    }
}
