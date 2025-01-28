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
            internalCall.playBGM(audioName);
        }
        public static void stopBGM(string audioName)
        {
            internalCall.stopSFX(audioName);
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
            internalCall.setBGMVol(volume);
        }
        public static double getBGMVol()
        {
            return internalCall.getBGMVol();
        }
        public static void setSFXVol(string audioName, double volume)
        {
            internalCall.setSFXVol(audioName, volume);
        }
        public static double getSFXVol(string audioName)
        {
            return internalCall.getSFXVol(audioName);
        }
    }
}
