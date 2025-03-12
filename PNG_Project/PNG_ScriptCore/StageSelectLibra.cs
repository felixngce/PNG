using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class StageSelectLibra : entityType
    {
        //0: Level 1
        //1: Level 2
        //2: Level 3
        //3: Level 4.1
        //4: Level 4.2
        //5: Level 5
        //6: Level 6
        //7: Level 7

        entityType[] refEntity = null;
        entityType[] transEntity = null;

        bool transitToLevel_1 = false;
        bool onUILevel_1 = false;
       

        private positionComponentType Level_1_Btn;
        private positionComponentType Level_2_Btn;
        private positionComponentType Level_31_Btn;
        private positionComponentType Level_32_Btn;
        private positionComponentType Level_4_Btn;
        private positionComponentType Level_5_Btn;
        private positionComponentType Level_6_Btn;
        private positionComponentType Level_7_Btn;
        private positionComponentType blackScreen;



        private vector2DType TexSize_1;
        private vector2DType TexSize_2;
        private vector2DType TexSize_31;
        private vector2DType TexSize_32;
        private vector2DType TexSize_4;
        private vector2DType TexSize_5;
        private vector2DType TexSize_6;
        private vector2DType TexSize_7;
        private vector2DType blackScreenTexSize;

        vector2DType currentCameraPos;
        vector2DType defaultCameraPos = new vector2DType(0.0f, 0.0f);

        float targetY = 0.0f;
        float camSpeed = 5.0f;

        void onCreate()
        {
            transitToLevel_1 = false;

            getReferencedEntities(ref refEntity);

            Level_1_Btn = refEntity[0].getComponent<positionComponentType>();
            refEntity[0].getTextureSize(out TexSize_1);

            Level_2_Btn = refEntity[1].getComponent<positionComponentType>();
            refEntity[1].getTextureSize(out TexSize_2);

            Level_31_Btn = refEntity[2].getComponent<positionComponentType>();
            refEntity[2].getTextureSize(out TexSize_31);

            Level_32_Btn = refEntity[3].getComponent<positionComponentType>();
            refEntity[3].getTextureSize(out TexSize_32);

            Level_4_Btn = refEntity[4].getComponent<positionComponentType>();
            refEntity[4].getTextureSize(out TexSize_4);

            Level_5_Btn = refEntity[5].getComponent<positionComponentType>();
            refEntity[5].getTextureSize(out TexSize_5);

            Level_6_Btn = refEntity[6].getComponent<positionComponentType>();
            refEntity[6].getTextureSize(out TexSize_6);

            Level_7_Btn = refEntity[7].getComponent<positionComponentType>();
            refEntity[7].getTextureSize(out TexSize_7);

            blackScreen = refEntity[8].getComponent<positionComponentType>();
            refEntity[8].getTextureSize(out blackScreenTexSize);

            Array.Resize(ref transEntity, refEntity.Count() - 8);
            transEntity[0] = refEntity[8];
        }

        void onUpdate(double dt)
        {
            //Console.WriteLine("nihao");
            #region Start Game
            if (transitToLevel_1)
            {
                
                sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 0);
                cameraType.setPosition(defaultCameraPos);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            #endregion

            #region Camera Movement
            cameraType.getPosition(out currentCameraPos);
            targetY = currentCameraPos.y + 10.0f;

            if (currentCameraPos.y > -(1030.0f))
            {
                currentCameraPos.y -= camSpeed * 2;

                // Clamp to the target position to prevent overshooting
                if (currentCameraPos.y > targetY)
                {
                    currentCameraPos.y = targetY;
                }

                cameraType.setPosition(currentCameraPos);
            }
            #endregion
            

            #region UI
            inputType.getCurMousePos(out vector2DType mousePos);
            Console.WriteLine(Level_1_Btn.pos.y);
            #region Level 1 Button
            if (Utility.isAonB(mousePos, Level_1_Btn.pos, TexSize_1.x, TexSize_1.y))
            {
                Console.WriteLine("hello");
                if (!onUILevel_1)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_1 = true;
                }
                toggleHighlightLevelButton(true, Level_1_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_1 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_1_Btn);
                onUILevel_1 = false;
            }
            #endregion
            #endregion


        }

        private async void PlayCustomBGAnimation()
        {
            for (int i = 1; i <= 6; i++)
            {
                SwitchBGTexture(i);
                await Task.Delay(100); // 0.1 seconds
            }

            for (int i = 6; i >= 1; i--)
            {
                SwitchBGTexture(i);
                await Task.Delay(100); // 0.1 seconds
            }

            // Recursive loop
            PlayCustomBGAnimation();
        }

        private void SwitchBGTexture(int texIndex)
        {
            textureComponentType tileTex = getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = $"Stage_Select_BG_{texIndex.ToString()}";
            tileTex.texture = newTex;
        }

        void toggleHighlightLevelButton(bool isHighlight, positionComponentType button)
        {
            textureComponentType tileTex = button.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Button Level_NewLevel_Click" : "Button Level_NewLevel_Normal"; ;
            tileTex.texture = newTex;
        }

        
        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region Visual Transition
            colorComponentType colorClass = entities[0].getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = (float)(accumulatedTime / transitionTime);
            colorClass.color = color;
            #endregion

            #region Audio Transition
            if (accumulatedTime > transitionTime - 0.5)
            {
                audioType.stopBGM();
                accumulatedTime = transitionTime - 0.5;
            }
            audioType.setBGMVol(1.0 - accumulatedTime / (transitionTime - 0.5));
            #endregion
        }
    }
}
