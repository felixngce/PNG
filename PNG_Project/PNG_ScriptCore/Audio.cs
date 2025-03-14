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
            if (currentBGM != audioName)
            {
                currentBGM = audioName;
                internalCall.playBGM(audioName);
            }
            else
            {
                internalCall.unpauseBGM(audioName);
            }
            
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
            bgmVol = volume;
        }
        /*
		\brief
			set the BGM volume during transition. The volume variable wont be updated during transition
		\param audioName
			std::string, BGM name (without extension)
		\param volume
			double, volume (range from 0 smallest to 1 largest)
		*/
        public static void setBGMVolAtTransition(double volume)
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
            //return internalCall.getBGMVol();
            return bgmVol;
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
            sfxVol = volume;
        }
        /*
		\brief
			get the SFX volume
		\return
			double, volume (range from 0 smallest to 1 largest)
		*/
        public static double getSFXVol()
        {
            //return internalCall.getSFXVol();
            return sfxVol;
        }
        /*
		\brief
			set the Master volume
		\param volume
			double, volume (range from 0 smallest to 1 largest)
		*/
        public static void setMasterVol(double volume)
        {
            internalCall.setMasterVol(volume);
            masterVol = volume;
        }
        /*
		\brief
			get the Master volume
		\return
			double, volume (range from 0 smallest to 1 largest)
		*/
        public static double getMasterVol()
        {
            //return internalCall.getMasterVol();
            return masterVol;
        }

        private static string currentBGM;

        private static double masterVol = 1;
        private static double sfxVol = 1;
        private static double bgmVol = 1;

    }
}
