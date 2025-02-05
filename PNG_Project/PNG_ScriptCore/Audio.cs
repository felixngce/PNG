using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public static class audioType{
        public static void playBGM(string audioName)
        {
            currentBGM = audioName;
            internalCall.playBGM(audioName);
        }
        public static void stopBGM()
        {
            internalCall.stopBGM();
        }
        public static void playSFX(string audioName)
        {
            internalCall.playSFX(audioName);
        }
        public static void stopSFX(string audioName)
        {
            internalCall.stopSFX(audioName);
        }

        public static void setBGMVol(double volume)
        {
            internalCall.setBGMVol(currentBGM, volume);
        }
        public static double getBGMVol()
        {
            return internalCall.getBGMVol();
        }
        public static void setSFXVol(double volume)
        {
            internalCall.setSFXVol(volume);
        }
        public static double getSFXVol()
        {
            return internalCall.getSFXVol();
        }

        private static string currentBGM;
    }
}
