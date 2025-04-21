/* Start Header
*****************************************************************/
/*!
\file   StageSelectLibra.cs
\author Sherrayne Chloe Tay, tay.h, 2301525

\par	tay.h@digipen.edu

\date Mar 10, 2025
\brief this is cs for the stage select for libra

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Reflection.Emit;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class SplashScreen : entityType
    {
        

        entityType[] refEntity = null;
        entityType[] transEntity = null;

        bool transitToMainMenu = false;
        //bool onUIMainMenu = false;

    

        private positionComponentType splashScreen;
     
        
        private vector2DType splashScreenTexSize;

        private enum SplashState { FadeIn, Hold, FadeOut, Done }
        private SplashState splashState = SplashState.FadeIn;

        private float splashAlpha = 0f;
        private float fadeSpeed = 0.8f; // Adjust as needed (alpha per second)
        private float holdTime = 3f;
        private float holdTimer = 0f;


        void onCreate()
        {


            transitToMainMenu = false;
           

            getReferencedEntities(ref refEntity);

            splashScreen = refEntity[0].getComponent<positionComponentType>();
            refEntity[0].getTextureSize(out splashScreenTexSize);


        }

        void onUpdate(double dt)
        {


            if (splashState == SplashState.Done)
            {
                if (!transitToMainMenu)
                    transitToMainMenu = true;

                sceneType.endSceneTransition(getNextScene(sceneType.getCurrentScene()), transitionFunction, transEntity, dt, 0);
                return;
            }

            colorComponentType colorClass = refEntity[0].getComponent<colorComponentType>();
            colorType color = colorClass.color;

            switch (splashState)
            {
                case SplashState.FadeIn:
                    splashAlpha += (float)(dt * fadeSpeed);
                    if (splashAlpha >= 1f)
                    {
                        splashAlpha = 1f;
                        splashState = SplashState.Hold;
                    }
                    break;

                case SplashState.Hold:
                    holdTimer += (float)dt;
                    if (holdTimer >= holdTime)
                    {
                        splashState = SplashState.FadeOut;
                    }
                    break;

                case SplashState.FadeOut:
                    splashAlpha -= (float)(dt * fadeSpeed);
                    if (splashAlpha <= 0f)
                    {
                        splashAlpha = 0f;
                        splashState = SplashState.Done;
                    }
                    break;
            }

            color.a = splashAlpha;
            colorClass.color = color;

        }


        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            
        }

        string getNextScene(string curScene)
        {
            if (curScene == "Splash_Screen")
            {
                return "Splash_Screen2";
            }
            else return "Main_Menu";
        }

       
    }


}
