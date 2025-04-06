/* Start Header
*****************************************************************/
/*!
\file   StageSelect.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447
        Sherrayne Chloe Tay, tay.h, 2301525

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu
        tay.h@digipen.edu

\date Mar 10, 2025
\brief this is cs for the stage select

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
using System.Text;
using System.Threading;
using System.Threading.Tasks;

namespace png
{
    public class centerType
    {
        public bool useTextBox(positionComponentType btn)
        {
            if (owner == null)
            {
                owner = btn;
                return true;
            }
            else
            {
                Console.WriteLine("Collide");
                return false;
            }
        }
        public void releaseCenter()
        {
            owner = null;
        }
        public bool haveOwner()
        {
            return owner != null;
        }
        public bool isOwner(positionComponentType btn)
        {
            return haveOwner() && owner == btn;
        }
        private positionComponentType owner = null;
    }
    public class StageSelect : entityType
    {
        //0: Libra
        //1: Gemini
        entityType[] refEntity = null;
        entityType[] transEntity = null;

        string name = "";

        bool transitToLibraLevelSelect = false;
        bool transitToGeminiLevelSelect = false;
        bool transitToMainMenu = false;
        bool transitToAquariusLevelSelect = false;
        bool transitToBonusLevelSelect = false;
        bool onUILibra = false;
        bool onUIGemini = false;
        bool onUIBackBtn = false;
        bool onUIAquarius = false;
        bool onUIBonus = false;

        private positionComponentType backBtn;
        private positionComponentType blackScreen;

        private positionComponentType libraBtn;
        private positionComponentType geminiBtn;
        private positionComponentType aquariusBtn;
        private positionComponentType scorpioBtn;
        private positionComponentType cancerBtn;
        private positionComponentType piscesBtn;
        private positionComponentType taurusBtn;
        private positionComponentType virgoBtn;
        private positionComponentType capricornBtn;
        private positionComponentType ariesBtn;
        private positionComponentType leoBtn;
        private positionComponentType saggiBtn;

        private positionComponentType bonusStageBtn;
        private colorComponentType bonusStageBtnColor;
        private colorComponentType stageName;
        private colorComponentType scrollUpImg;

        private xformComponentType libraBtnScale;
        private xformComponentType geminiBtnScale;
        private xformComponentType aquariusBtnScale;
        private xformComponentType scorpioBtnScale;
        private xformComponentType cancerBtnScale;
        private xformComponentType piscesBtnScale;
        private xformComponentType taurusBtnScale;
        private xformComponentType virgoBtnScale;
        private xformComponentType capricornBtnScale;
        private xformComponentType ariesBtnScale;
        private xformComponentType leoBtnScale;
        private xformComponentType saggiBtnScale;
        private xformComponentType wheelOuterBtnScale;
        private xformComponentType wheelInnerBtnScale;
        private xformComponentType girlCenterPieceScale;
        bool hasScrolledUp = false; bool hasScrolledDown = true;

        
        private vector2DType backBtnTexSize;
        private vector2DType blackScreenTexSize;

        private vector2DType libraTexSize;
        private vector2DType geminiTexSize;
        private vector2DType aquariusTexSize;
        private vector2DType scorpioTexSize;
        private vector2DType cancerTexSize;
        private vector2DType piscesTexSize;
        private vector2DType taurusTexSize;
        private vector2DType virgoTexSize;
        private vector2DType capricornTexSize;
        private vector2DType ariesTexSize;
        private vector2DType leoTexSize;
        private vector2DType saggiTexSize;
        private vector2DType bonusStageTexSize;

        private textComponentType stageCounterText;
        private textComponentType levelCompleteText;
        private textComponentType libraText;
       // private textComponentType stageNameTex;


        //private colorComponentType geminiUnlockedImgColor;
        private positionComponentType geminiUnlockedImg;
        private vector2DType geminiUnlockedImgTexSize;
        private colorComponentType girlCenterPiece;
        private colorComponentType bonusStageSelect;

        private bool showGeminiImage = false;
        private double geminiImageTimer = 0.0f;
        static private bool geminiCompletionImageShown = false;
        private double  geminiSlideTimer = 0.0f;
        float geminiSlideSpeed = 300.0f; // pixels per second
        float geminiSlideDuration = 1.0f; // Slide in over 1 second

        public centerType center = new centerType();

        private bool entering = false;
        void onCreate()
        {
            transitToLibraLevelSelect = false;
            transitToGeminiLevelSelect = false;
            transitToAquariusLevelSelect = false;
            transitToMainMenu = false;
            transitToBonusLevelSelect = false;



            //PlayCustomBGAnimation();
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;
            if (sceneType.getLastScene() == "Opening_Cutscene")
            {
                entering = true;
                color.a = 1;
            }
            else
            {
                color.a = 0;
            }
            colorClass.color = color;

            getReferencedEntities(ref refEntity);

            libraBtn = refEntity[0].getComponent<positionComponentType>();
            refEntity[0].getTextureSize(out libraTexSize);
            libraBtnScale = refEntity[0].getComponent<xformComponentType>();

            geminiBtn = refEntity[1].getComponent<positionComponentType>();
            refEntity[1].getTextureSize(out geminiTexSize);
            geminiBtnScale = refEntity[1].getComponent<xformComponentType>();

            backBtn = refEntity[2].getComponent<positionComponentType>();
            refEntity[2].getTextureSize(out backBtnTexSize);

            blackScreen = refEntity[3].getComponent<positionComponentType>();
            refEntity[3].getTextureSize(out blackScreenTexSize);

            Array.Resize(ref transEntity, refEntity.Count() - 3);
            transEntity[0] = refEntity[3];

            stageCounterText = refEntity[4].getComponent<textComponentType>();

            geminiUnlockedImg = refEntity[5].getComponent<positionComponentType>();
            refEntity[5].getTextureSize(out geminiUnlockedImgTexSize);

            levelCompleteText = refEntity[6].getComponent<textComponentType>();

            girlCenterPiece = refEntity[7].getComponent<colorComponentType>();
            girlCenterPieceScale = refEntity[7].getComponent<xformComponentType>();

            libraText = refEntity[8].getComponent<textComponentType>();

            aquariusBtn = refEntity[9].getComponent<positionComponentType>();
            refEntity[9].getTextureSize(out aquariusTexSize);
            aquariusBtnScale = refEntity[9].getComponent<xformComponentType>();

            scorpioBtn = refEntity[10].getComponent<positionComponentType>();
            refEntity[10].getTextureSize(out scorpioTexSize);
            scorpioBtnScale = refEntity[10].getComponent<xformComponentType>();

            cancerBtn = refEntity[11].getComponent<positionComponentType>();
            refEntity[11].getTextureSize(out cancerTexSize);
            cancerBtnScale = refEntity[11].getComponent<xformComponentType>();

            piscesBtn = refEntity[12].getComponent<positionComponentType>();
            refEntity[12].getTextureSize(out piscesTexSize);
            piscesBtnScale = refEntity[12].getComponent<xformComponentType>();

            taurusBtn = refEntity[13].getComponent<positionComponentType>();
            refEntity[13].getTextureSize(out taurusTexSize);
            taurusBtnScale = refEntity[13].getComponent<xformComponentType>();

            virgoBtn = refEntity[14].getComponent<positionComponentType>();
            refEntity[14].getTextureSize(out virgoTexSize);
            virgoBtnScale = refEntity[14].getComponent<xformComponentType>();

            capricornBtn = refEntity[15].getComponent<positionComponentType>();
            refEntity[15].getTextureSize(out capricornTexSize);
            capricornBtnScale = refEntity[15].getComponent<xformComponentType>();

            ariesBtn = refEntity[16].getComponent<positionComponentType>();
            refEntity[16].getTextureSize(out ariesTexSize);
            ariesBtnScale = refEntity[16].getComponent<xformComponentType>();

            leoBtn = refEntity[17].getComponent<positionComponentType>();
            refEntity[17].getTextureSize(out leoTexSize);
            leoBtnScale = refEntity[17].getComponent<xformComponentType>();

            saggiBtn = refEntity[18].getComponent<positionComponentType>();
            refEntity[18].getTextureSize(out saggiTexSize);
            saggiBtnScale = refEntity[18].getComponent<xformComponentType>();

            wheelOuterBtnScale = refEntity[19].getComponent<xformComponentType>();

            wheelInnerBtnScale = refEntity[20].getComponent<xformComponentType>();

            bonusStageSelect = refEntity[21].getComponent<colorComponentType>();

            bonusStageBtn = refEntity[22].getComponent<positionComponentType>();
            refEntity[22].getTextureSize(out bonusStageTexSize);
            bonusStageBtnColor = refEntity[22].getComponent<colorComponentType>();

            stageName = refEntity[23].getComponent<colorComponentType>();

            scrollUpImg = refEntity[24].getComponent<colorComponentType>();



            cameraType.setPosition(cameraType.defaultCameraPos);
            //Play BGM
            audioType.playBGM("MainBGM");
            audioType.setBGMVol(audioType.getBGMVol());
            hideNumberOfLevelsCompleted("Libra", 8);
            centrePieceVisible(true);

            toggleHighlightGeminiButton(false);
            toggleHighlightAquariusButton(false);



        }

        void onUpdate(double dt)
        {

            #region onEnter
            if (entering)
            {
                entering = !sceneType.enterSceneTransition(enterTransitionFunction, transEntity, dt, 1.5);
                return;
            }
            #endregion
            #region Start Game
            if (transitToLibraLevelSelect)
            {
                sceneType.endSceneTransition("Stage_Select_Libra", transitionFunction, transEntity, dt, 0);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            if (transitToGeminiLevelSelect)
            {
                sceneType.endSceneTransition("Stage_Select_Gemini_2", transitionFunction, transEntity, dt, 0);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToMainMenu)
            {
                sceneType.endSceneTransition("Main_Menu", transitionFunction, transEntity, dt, 0);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToAquariusLevelSelect)
            {
                sceneType.endSceneTransition("Stage_Select_Aquarius", transitionFunction, transEntity, dt, 0);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToBonusLevelSelect)
            {
                sceneType.endSceneTransition("Bonus_Level_Select", transitionFunction, transEntity, dt, 0);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            #endregion
            #region UI
            inputType.getCurMousePos(out vector2DType mousePos);

            #region Libra Button
            if (Utility.isAonB(mousePos, libraBtn.pos.position, libraTexSize.x, libraTexSize.y) && !hasScrolledUp)
            {
                if (!onUILibra)
                {
                    audioType.playSFX("UIHover");
                    name = "Libra";
                    //hoverForNumberOfLevelsCompleted("Libra", 8);
                    
                    onUILibra = true;
                }
                useCenter(libraBtn);
                toggleHighlightLibraButton(true);

                animatorComponentType animator = refEntity[25].getComponent<animatorComponentType>();
                animatorType tempAnimator = animator.animator;
                tempAnimator.controllerName = animator.animator.controllerName;
                tempAnimator.toPlay = true;
                animator.animator = tempAnimator;

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToLibraLevelSelect = true;
                }
            }
            else
            {
                if (onUILibra)
                {
                    //hideNumberOfLevelsCompleted("Libra", 8);
                    releaseCenter(libraBtn);
                }
               
                toggleHighlightLibraButton(false);
                onUILibra = false;

                animatorComponentType animator = refEntity[25].getComponent<animatorComponentType>();
                animatorType tempAnimator = animator.animator;
                tempAnimator.controllerName = animator.animator.controllerName;
                tempAnimator.toPlay = false;
                animator.animator = tempAnimator;
            }
            #endregion

            #region Gemini Button
            if (Utility.isAonB(mousePos, geminiBtn.pos.position, geminiTexSize.x, geminiTexSize.y) && !hasScrolledUp)
            {
                if (!ProgressionController.AreAllLevelsCompleted("Libra", 8))
                {
                    // Show locked state
                    toggleHighlightGeminiButton(false); // optional: use a locked visual
                    Console.WriteLine("Gemini is locked until Libra is completed.");
                    return;
                }

                if (!onUIGemini)
                {
                    audioType.playSFX("UIHover");
                    name = "Gemini";
                    
                    onUIGemini = true;
                }
                //hoverForNumberOfLevelsCompleted("Gemini", 8);
                useCenter(geminiBtn);
                toggleHighlightGeminiButton(true);

                animatorComponentType animator = refEntity[26].getComponent<animatorComponentType>();
                animatorType tempAnimator = animator.animator;
                tempAnimator.controllerName = animator.animator.controllerName;
                tempAnimator.toPlay = true;
                animator.animator = tempAnimator;

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                   transitToGeminiLevelSelect = true;

                }
            }
            else
            {
                if (onUIGemini)
                {
                    //hideNumberOfLevelsCompleted("Gemini", 8);
                    releaseCenter(geminiBtn);
                }
                
                toggleHighlightGeminiButton(false);
                onUIGemini = false;
                animatorComponentType animator = refEntity[26].getComponent<animatorComponentType>();
                animatorType tempAnimator = animator.animator;
                tempAnimator.controllerName = animator.animator.controllerName;
                tempAnimator.toPlay = false;
                animator.animator = tempAnimator;
            }
            #endregion

            #region Aquarius Button
            if (Utility.isAonB(mousePos, aquariusBtn.pos.position, aquariusTexSize.x, aquariusTexSize.y) && !hasScrolledUp)
            {
                if (!ProgressionController.AreAllLevelsCompleted("Gemini", 8))
                {
                    // Show locked state
                    toggleHighlightAquariusButton(false); // optional: use a locked visual
                    Console.WriteLine("Aquarius is locked until Gemini is completed.");
                    return;
                }

                if (!onUIAquarius)
                {
                    audioType.playSFX("UIHover");
                    name = "Aquarius";
                    
                    onUIAquarius = true;
                }
                //hoverForNumberOfLevelsCompleted("Aquarius", 8);
                useCenter(aquariusBtn);
                toggleHighlightAquariusButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToAquariusLevelSelect = true;

                }
            }
            else
            {
                if (onUIAquarius)
                {
                    //hideNumberOfLevelsCompleted("Aquarius", 8);
                    releaseCenter(aquariusBtn);
                }
                
                toggleHighlightAquariusButton(false);
                onUIAquarius = false;
            }
            #endregion

            if (center.isOwner(libraBtn))
            {
                hoverForNumberOfLevelsCompleted("Libra", 8);
            }
            else if (center.isOwner(geminiBtn)) { 
                hoverForNumberOfLevelsCompleted("Gemini", 8);
            }
            else if (center.isOwner(aquariusBtn))
            {
                hoverForNumberOfLevelsCompleted("Aquarius", 8);
            }
            else
            {
                centrePieceVisible(true);
            }

            #region Bonus Stage Button
            if (Utility.isAonB(mousePos, bonusStageBtn.pos.position, bonusStageTexSize.x, bonusStageTexSize.y) && hasScrolledUp)
            {
                if (!ProgressionController.AreAllLevelsCompleted("Aquarius", 8))
                {
                    // Show locked state
                    toggleHighlightBonusStageButton(false); // optional: use a locked visual
                    Console.WriteLine("Aquarius is locked until Libra is completed.");
                    return;
                }

                if (!onUIBonus)
                {
                    audioType.playSFX("UIHover");
                    //hoverForNumberOfLevelsCompleted("Aquarius", 8);
                    Console.WriteLine("i am hovering");
                    onUIBonus = true;
                }
                toggleHighlightBonusStageButton(true);


                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToBonusLevelSelect = true;

                }
            }
            else
            {

                toggleHighlightBonusStageButton(false);
                onUIBonus = false;
            }
            #endregion

            inputType.mouseScroll(out double xoffSet, out double yOffset);
            if (xoffSet > 0 && !hasScrolledUp)
            {
                hasScrolledUp = true;
                hasScrolledDown = false;

                float scaleMultiplier = 1.6393f; // You can change this to any factor you like
                scrollUpImgVisible(false);
                // Create a list of all the xform components
                xformComponentType[] buttonScales = new xformComponentType[]
                {
                    libraBtnScale, geminiBtnScale, girlCenterPieceScale, aquariusBtnScale,
                    scorpioBtnScale, cancerBtnScale, piscesBtnScale, taurusBtnScale,
                    virgoBtnScale, capricornBtnScale, ariesBtnScale, leoBtnScale,
                    saggiBtnScale, wheelOuterBtnScale, wheelInnerBtnScale
                };

                foreach (var xform in buttonScales)
                {
                    xFormType tf = xform.transform;
                    tf.scale.x /= scaleMultiplier;
                    tf.scale.y /= scaleMultiplier;
                    xform.transform = tf;
                }

                // Apply new positions manually
                // Libra
                posType newPos = libraBtn.pos;
                newPos.position.x = 0.00f;
                newPos.position.y = -181.00f;
                libraBtn.pos = newPos;

                // Gemini
                newPos = geminiBtn.pos;
                newPos.position.x = 90.36f;
                newPos.position.y = -156.67f;
                geminiBtn.pos = newPos;

                // Aquarius
                newPos = aquariusBtn.pos;
                newPos.position.x = 155.82f;
                newPos.position.y = -90.22f;
                aquariusBtn.pos = newPos;

                // Scorpio
                newPos = scorpioBtn.pos;
                newPos.position.x = 180.00f;
                newPos.position.y = 0.00f;
                scorpioBtn.pos = newPos;

                // Cancer
                newPos = cancerBtn.pos;
                newPos.position.x = 155.82f;
                newPos.position.y = 90.22f;
                cancerBtn.pos = newPos;

                // Pisces
                newPos = piscesBtn.pos;
                newPos.position.x = 90.36f;
                newPos.position.y = 156.67f;
                piscesBtn.pos = newPos;

                // Taurus
                newPos = taurusBtn.pos;
                newPos.position.x = 0.00f;
                newPos.position.y = 181.00f;
                taurusBtn.pos = newPos;

                // Virgo
                newPos = virgoBtn.pos;
                newPos.position.x = -90.36f;
                newPos.position.y = 156.67f;
                virgoBtn.pos = newPos;

                // Capricorn
                newPos = capricornBtn.pos;
                newPos.position.x = -155.82f;
                newPos.position.y = 90.22f;
                capricornBtn.pos = newPos;

                // Aries
                newPos = ariesBtn.pos;
                newPos.position.x = -180.00f;
                newPos.position.y = 0.00f;
                ariesBtn.pos = newPos;

                // Leo
                newPos = leoBtn.pos;
                newPos.position.x = -155.82f;
                newPos.position.y = -90.22f;
                leoBtn.pos = newPos;

                // Sagittarius
                newPos = saggiBtn.pos;
                newPos.position.x = -90.36f;
                newPos.position.y = -156.67f;
                saggiBtn.pos = newPos;
                bonusStageSelectVisible(true);
               

            }
            else if (xoffSet < 0 && !hasScrolledDown)
            {
                hasScrolledDown = true;
                hasScrolledUp = false;
                float scaleMultiplier = 1.6393f; // You can change this to any factor you like

                scrollUpImgVisible(true);
                // Create a list of all the xform components
                xformComponentType[] buttonScales = new xformComponentType[]
                {
                    libraBtnScale, geminiBtnScale, girlCenterPieceScale, aquariusBtnScale,
                    scorpioBtnScale, cancerBtnScale, piscesBtnScale, taurusBtnScale,
                    virgoBtnScale, capricornBtnScale, ariesBtnScale, leoBtnScale,
                    saggiBtnScale, wheelOuterBtnScale, wheelInnerBtnScale
                };

                foreach (var xform in buttonScales)
                {
                    xFormType tf = xform.transform;
                    tf.scale.x *= scaleMultiplier;
                    tf.scale.y *= scaleMultiplier;
                    xform.transform = tf;
                }

                // Apply new positions manually
                // Libra
                posType newPos = libraBtn.pos;
                newPos.position.x = 0.00f;
                newPos.position.y = -296.00f;
                libraBtn.pos = newPos;

                // Gemini
                newPos = geminiBtn.pos;
                newPos.position.x = 148.00f;
                newPos.position.y = -258.00f;
                geminiBtn.pos = newPos;

                // Aquarius
                newPos = aquariusBtn.pos;
                newPos.position.x = 256.00f;
                newPos.position.y = -148.00f;
                aquariusBtn.pos = newPos;

                // Scorpio
                newPos = scorpioBtn.pos;
                newPos.position.x = 295.50f;
                newPos.position.y = 0.00f;
                scorpioBtn.pos = newPos;

                // Cancer
                newPos = cancerBtn.pos;
                newPos.position.x = 256.00f;
                newPos.position.y = 148.00f;
                cancerBtn.pos = newPos;

                // Pisces
                newPos = piscesBtn.pos;
                newPos.position.x = 148.00f;
                newPos.position.y = 258.00f;
                piscesBtn.pos = newPos;

                // Taurus
                newPos = taurusBtn.pos;
                newPos.position.x = 0.00f;
                newPos.position.y = 296.00f;
                taurusBtn.pos = newPos;

                // Virgo
                newPos = virgoBtn.pos;
                newPos.position.x = -148.00f;
                newPos.position.y = 258.00f;
                virgoBtn.pos = newPos;

                // Capricorn
                newPos = capricornBtn.pos;
                newPos.position.x = -256.00f;
                newPos.position.y = 148.00f;
                capricornBtn.pos = newPos;

                // Aries
                newPos = ariesBtn.pos;
                newPos.position.x = -295.00f;
                newPos.position.y = 0.00f;
                ariesBtn.pos = newPos;

                // Leo
                newPos = leoBtn.pos;
                newPos.position.x = -256.00f;
                newPos.position.y = -148.00f;
                leoBtn.pos = newPos;

                // Sagittarius
                newPos = saggiBtn.pos;
                newPos.position.x = -148.00f;
                newPos.position.y = -258.00f;
                saggiBtn.pos = newPos;
                bonusStageSelectVisible(false);

                
            }
           

            #region Back Button
            if (Utility.isAonB(mousePos, backBtn.pos.position, backBtnTexSize.x, backBtnTexSize.y))
            {
                if (!onUIBackBtn)
                {
                    audioType.playSFX("UIHover");
                    onUIBackBtn = true;
                }
                toggleHighlightBackButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToMainMenu = true;

                }
            }
            else
            {
                toggleHighlightBackButton(false);
                onUIBackBtn = false;
            }
            #endregion
            #endregion
            if (!geminiCompletionImageShown && ProgressionController.AreAllLevelsCompleted("Libra", 8) && (ProgressionController.GetCompletedLevelCount("Gemini", 8) == 0))
            {
                
                showGeminiImage = true;
                geminiImageTimer = 3.0f; // Show for 5 seconds
                geminiCompletionImageShown = true;

                geminiSlideTimer = 0.0f;
                Console.WriteLine("Libra completed! Slide in Gemini image.");
            }

            // Show image while timer is active
            if (showGeminiImage)
            {
                float targetX = 700.53f;

                /*
                colorType color = geminiUnlockedImgColor.color;
                color.a = 1.0f;
                geminiUnlockedImgColor.color = color;
                */
                // If image hasn't reached target position

                posType tempPos = geminiUnlockedImg.pos;
                vector2DType currentPos = tempPos.position;

                if (currentPos.x > targetX)
                {
                    currentPos.x -= geminiSlideSpeed * (float)dt;

                    // Clamp to avoid overshooting
                    if (currentPos.x < targetX)
                        currentPos.x = targetX;

                    tempPos.position = currentPos;
                    geminiUnlockedImg.pos = tempPos;
                }


                else
                {
                    // Image is fully visible; start timer
                    geminiImageTimer -= dt;

                    if (geminiImageTimer <= 0.0)
                    {
                        // Hide the image
                        /*color.a = 0.0f;
                        geminiUnlockedImgColor.color = color;
                        */
                        // Hide the image by moving it back off screen
                        currentPos.x = 1180.53f;
                        tempPos.position = currentPos;
                        geminiUnlockedImg.pos = tempPos;

                        showGeminiImage = false;

                        Console.WriteLine("Hiding image after 5 seconds.");
                    }
                }
            }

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

        void toggleHighlightLibraButton(bool isHighlight)
        {
            textureComponentType tileTex = libraBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Stage_Button_Libra_Glow" : "Stage_Button_Libra";
            tileTex.texture = newTex;
        }

        void toggleHighlightGeminiButton(bool isHighlight)
        {
            textureComponentType tileTex = geminiBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;

            if (!ProgressionController.AreAllLevelsCompleted("Libra", 8))
            {
                newTex.textureName = "Stage_Button_Locked";
            }
            else { 
                newTex.textureName = isHighlight ? "Stage_Button_Gemini_Glow" : "Stage_Button_Gemini";
            }
            tileTex.texture = newTex;
        }

        void toggleHighlightAquariusButton(bool isHighlight)
        {
            textureComponentType tileTex = aquariusBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;

            if (!ProgressionController.AreAllLevelsCompleted("Gemini", 8))
            {
                newTex.textureName = "Stage_Button_Locked";
            }
            else
            {
                newTex.textureName = isHighlight ? "Stage_Button_Aquarius_Glow" : "Stage_Button_Aquarius";
            }
            tileTex.texture = newTex;
        }

        void toggleHighlightBonusStageButton(bool isHighlight)
        {
            textureComponentType tileTex = bonusStageBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;

            if (!ProgressionController.AreAllLevelsCompleted("Aquarius", 8))
            {
                newTex.textureName = "Stage_Selection_Bonus_Locked";
            }
            else
            {
                newTex.textureName = isHighlight ? "Stage_Selection_Bonus_Hover" : "Stage_Selection_Bonus_Unlock";
            }
            tileTex.texture = newTex;
        }

        void toggleHighlightBackButton(bool isHighlight)
        {
            textureComponentType tileTex = backBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "BackSelected_Glow" : "BackSelected";
            tileTex.texture = newTex;
        }

        void hoverForNumberOfLevelsCompleted(string stage, int levelsCount)
        {
            //centrePieceVisible(false);
            //Console.WriteLine($"{ProgressionController.GetCompletedLevelCount(stage, levelsCount)}/8 Level Unlocked");

            int unlockedLevels = ProgressionController.GetCompletedLevelCount(stage, levelsCount);
            // int totalStages = 8;
  
            string formattedLevel = unlockedLevels.ToString("D2");

            string formattedLevelsCount = levelsCount.ToString("D2");

            textType newText = stageCounterText.text;
            newText.textName = $"{formattedLevel}/{formattedLevelsCount}";
            stageCounterText.text = newText;

            textType newText2 = levelCompleteText.text;
            newText2.textName = "Levels Completed:";
            levelCompleteText.text = newText2;

            stageNameTexture();
            colorComponentType colorClass = stageName;
            colorType color = colorClass.color;
            color.a = 1 ;
            colorClass.color = color;

        }

        private void centrePieceVisible(bool value)
        {
            colorComponentType colorClass = girlCenterPiece;
            colorType color = colorClass.color;
            color.a = value ? 1 : 0;
            colorClass.color = color;
        }

        private void scrollUpImgVisible(bool value)
        {
            colorComponentType colorClass = scrollUpImg;
            colorType color = colorClass.color;
            color.a = value ? 1 : 0;
            colorClass.color = color;
        }

        private void bonusStageSelectVisible(bool value)
        {
            colorComponentType colorClass = bonusStageSelect;
            colorType color = colorClass.color;
            color.a = value ? 1 : 0;
            colorClass.color = color;

            colorComponentType colorClass2 = bonusStageBtnColor;
            colorType color2 = colorClass2.color;
            color2.a = value ? 1 : 0;
            colorClass2.color = color2;
            
        }
        void stageNameTexture()
        {
            textureComponentType tileTex = stageName.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;

            if (name == "Libra")
            {
                newTex.textureName = "Libra";
            }
            else if (name == "Gemini")
            {
                newTex.textureName = "Gemini";
            }
            else if (name == "Aquarius")
            {
                newTex.textureName = "Aquarius";
            }
            else
            {
                return;
            }
            tileTex.texture = newTex;
        }

            void hideNumberOfLevelsCompleted(string stage, int levelsCount)
        {
            //centrePieceVisible(true);
            textType newText = stageCounterText.text;
            newText.textName = "";
            stageCounterText.text = newText;
            textType newText2 = levelCompleteText.text;
            newText2.textName = "";
            levelCompleteText.text = newText2;

            colorComponentType colorClass = stageName;
            colorType color = colorClass.color;
            color.a = 0;
            colorClass.color = color;
        }

        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
           
        }

        void enterTransitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region Visual Transition
            if (accumulatedTime > 0.2)
            {
                colorComponentType colorClass = getComponent<colorComponentType>();
                colorType color = colorClass.color;
                color.a = 1.0f - (float)(accumulatedTime / transitionTime);
                colorClass.color = color;
            }
            
            #endregion

            #region Audio Transition
            audioType.setBGMVolAtTransition(audioType.getBGMVol() * (accumulatedTime / transitionTime));
            #endregion
        }

        private void useCenter(positionComponentType btn)
        {
            center.useTextBox(btn);
            centrePieceVisible(false);
        }

        private void releaseCenter(positionComponentType btn)
        {
            center.releaseCenter();
            if (btn == libraBtn)
            {
                hideNumberOfLevelsCompleted("Libra", 8);
            }
            else if (btn == geminiBtn)
            {
                hideNumberOfLevelsCompleted("Gemini", 8);
            }
            else if (btn == aquariusBtn)
            {
                hideNumberOfLevelsCompleted("Aquarius", 8);
            }
            else
            {

            }
        }

    }
}
