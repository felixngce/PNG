/* Start Header
*****************************************************************/
/*!
\file   InternalCall.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par	harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the internal calls

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal static class internalCall
    {
        #region Component

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void spriteSheetComponentGetData(ulong entityID, out spriteSheetType ss);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void spriteSheetComponenSetData(ulong entityID, ref spriteSheetType ss);


        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void animatorComponentGetData(ulong entityID, out animatorType animator);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void animatorComponentSetData(ulong entityID, ref animatorType animator);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void deleteAnimatorComponent(ulong entityID);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void deleteSpriteSheetComponent(ulong entityID);



        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void positionComponentGetData(ulong entityID, out vector2DType position);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void positionComponenSetData(ulong entityID, ref vector2DType position);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void xformComponentGetData(ulong entityID, out xFormType position);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void xformComponentSetData(ulong entityID, ref xFormType position);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void colorComponentGetData(ulong entityID, out colorType color);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void colorComponentSetData(ulong entityID, ref colorType color);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void velocityComponentGetData(ulong entityID, out velocityType velocity);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void velocityComponentSetData(ulong entityID, ref velocityType velocity);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void textureComponentGetData(ulong entityID, out textureType texture);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void textureComponentSetData(ulong entityID, ref textureType texture);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void textComponentGetData(ulong entityID, out textType text);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void textComponentSetData(ulong entityID, ref textType text);

        #endregion
        #region Entity
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static bool entityHasComponent(ulong entityID, Type componentType);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static ulong getReferencedEntity(ulong entityID, int index);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static ulong getReferencedEntitySize(ulong entityID);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static ulong loadPrefab(string prefabName);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static ulong removeEntity(ulong entityID);
        #endregion

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void getTextureSize(ulong entityID, out vector2DType texSize);
        
        #region Input
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void getSceneMousePosition(out vector2DType position);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static bool isMousePressed(int button);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static bool isMouseReleased(int button);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void mouseScroll(out double xOffset, out double yOffset);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void resetMouseScroll();
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static bool isKeyDown(int button);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static bool isKeyReleased(int button);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static bool isKeyPressed(int button);
        #endregion
        #region Scene
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static string getCurrentScene();
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void loadScene(string scene);
        #endregion
        #region Game
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void quitGame();
        #endregion
        #region Audio
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void playBGM(string audioName); 
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void stopBGM(string audioName);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void unpauseBGM(string audioName);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void playSFX(string audioName);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void setBGMVol(string audioName, double volume);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static double getBGMVol();
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void setSFXVol(double volume);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static double getSFXVol();
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void setMasterVol(double volume);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static double getMasterVol();
        #endregion
        #region Camera
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void getCamPosition(out float x, out float y);
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void setCamPosition(float x, float y);
        #endregion
        #region Error
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void errorThrow(string message);
        #endregion


    }
}
