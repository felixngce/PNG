using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class StageSelectGemini : entityType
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
        private positionComponentType Level_3_Btn;
        private positionComponentType Level_4_Btn;
        private positionComponentType Level_5_Btn;
        private positionComponentType Level_6_Btn;
        private positionComponentType Level_7_Btn;
        private positionComponentType Level_8_Btn;
        private positionComponentType Level_9_Btn;
        private positionComponentType Level_10_Btn;
        private positionComponentType Level_11_Btn;
        private positionComponentType Level_12_Btn;
        private positionComponentType back_Btn;
        private positionComponentType blackScreen;

        private vector2DType TexSize_1;
        private vector2DType TexSize_2;
        private vector2DType TexSize_3;
        private vector2DType TexSize_4;
        private vector2DType TexSize_5;
        private vector2DType TexSize_6;
        private vector2DType TexSize_7;
        private vector2DType TexSize_8;
        private vector2DType TexSize_9;
        private vector2DType TexSize_10;
        private vector2DType TexSize_11;
        private vector2DType TexSize_12;
        private vector2DType TexSize_backBtn;
        private vector2DType blackScreenTexSize;

        vector2DType currentCameraPos;
        vector2DType defaultCameraPos = new vector2DType(0.0f, 0.0f);

        float targetY = 0.0f;
        float camSpeed = 5.0f;

        public static bool camTransit = true;
       

        void onCreate()
        {

           // transitToLevel_1 = false;

            getReferencedEntities(ref refEntity);

            Level_1_Btn = refEntity[0].getComponent<positionComponentType>();
            refEntity[0].getTextureSize(out TexSize_1);

            Level_2_Btn = refEntity[1].getComponent<positionComponentType>();
            refEntity[1].getTextureSize(out TexSize_2);

            Level_3_Btn = refEntity[2].getComponent<positionComponentType>();
            refEntity[2].getTextureSize(out TexSize_3);

            Level_4_Btn = refEntity[3].getComponent<positionComponentType>();
            refEntity[3].getTextureSize(out TexSize_4);

            Level_5_Btn = refEntity[4].getComponent<positionComponentType>();
            refEntity[4].getTextureSize(out TexSize_5);

            Level_6_Btn = refEntity[5].getComponent<positionComponentType>();
            refEntity[5].getTextureSize(out TexSize_6);

            Level_7_Btn = refEntity[6].getComponent<positionComponentType>();
            refEntity[6].getTextureSize(out TexSize_7);

            Level_8_Btn = refEntity[7].getComponent<positionComponentType>();
            refEntity[7].getTextureSize(out TexSize_8);

            Level_9_Btn = refEntity[8].getComponent<positionComponentType>();
            refEntity[8].getTextureSize(out TexSize_9);

            Level_10_Btn = refEntity[9].getComponent<positionComponentType>();
            refEntity[9].getTextureSize(out TexSize_10);

            Level_11_Btn = refEntity[10].getComponent<positionComponentType>();
            refEntity[10].getTextureSize(out TexSize_11);

            Level_12_Btn = refEntity[11].getComponent<positionComponentType>();
            refEntity[11].getTextureSize(out TexSize_12);

            back_Btn = refEntity[12].getComponent<positionComponentType>();
            refEntity[12].getTextureSize(out TexSize_backBtn);

            blackScreen = refEntity[13].getComponent<positionComponentType>();
            refEntity[13].getTextureSize(out blackScreenTexSize);

            Array.Resize(ref transEntity, refEntity.Count() - 13);
            transEntity[0] = refEntity[13];
            
            //InitializeButtons();
            //UpdateLevelTextures("Libra"); // Example stage
        }

        void onUpdate(double dt)
        {
            
            //Console.WriteLine("nihao");
            #region Start Game
            if (transitToLevel_1)
            {

                sceneType.endSceneTransition("Game_Gemini-1", transitionFunction, transEntity, dt, 0);
                cameraType.setPosition(defaultCameraPos);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
           
            #endregion
             
            
            #region Camera Movement
            if (!camTransit)
            {
                float x = 0.0f;
                float y = -(1030.0f);
                cameraType.setPosition(x, y);
            }

            else
            {
                cameraType.getPosition(out currentCameraPos);
                targetY = currentCameraPos.y + 10.0f;

                if (currentCameraPos.y > -(1060.0f))
                {
                    currentCameraPos.y -= camSpeed * 2;

                    // Clamp to the target position to prevent overshooting
                    if (currentCameraPos.y > targetY)
                    {
                        currentCameraPos.y = targetY;
                    }

                    cameraType.setPosition(currentCameraPos);
                }

            }


            #endregion
            
            
            #region UI
            inputType.getCurMousePos(out vector2DType mousePos);
            #region Level 1 Button
            if (Utility.isAonB(mousePos, Level_1_Btn.pos, TexSize_1.x, TexSize_1.y))
            {


                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 1 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Libra", 1);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_1_Btn);
                    //audioType.playSFX("UIHover");
                    onUILevel_1 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");
                        transitToLevel_1 = false;
                    }

                    return;
                }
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

        #region Change Button States
        void toggleHighlightLevelButton(bool isHighlight, positionComponentType button)
        {
            textureComponentType tileTex = button.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;

            if (newTex.textureName == "Button Level_NewLevel_Normal Small" && isHighlight)
            {
                newTex.textureName = "Button Level_NewLevel_Click Small";
            }
            else if (newTex.textureName == "Button Level_NewLevel_Click Small" && !isHighlight)
            {
                newTex.textureName = "Button Level_NewLevel_Normal Small";
            }
            else if (newTex.textureName == "Button Level_CompletedLevel_Normal" && isHighlight)
            {
                newTex.textureName = "Button Level_CompletedLevel_Clicked";
            }
            else if (newTex.textureName == "Button Level_CompletedLevel_Clicked" && !isHighlight)
            {
                newTex.textureName = "Button Level_CompletedLevel_Normal";
            }
            else if (newTex.textureName == "BackSelected" && isHighlight)
            {
                newTex.textureName = "BackSelected_Glow";
            }
            else if (newTex.textureName == "BackSelected_Glow" && !isHighlight)
            {
                newTex.textureName = "BackSelected";
            }
            else
            {
                return;
            }


            tileTex.texture = newTex;


        }
        #endregion

    }
}
