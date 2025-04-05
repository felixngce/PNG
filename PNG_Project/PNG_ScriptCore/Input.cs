/* Start Header
*****************************************************************/
/*!
\file   Input.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par	harriman.yuen@digipen.edu

\date   Mar 10, 2025
\brief  this is cs for the input

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    /*
        enum class that represent the keycode
    */
    public enum keycodeType
    {
        kSPACE              = 32,
        kAPOSTROPHE         = 39,  /* ' */
        kCOMMA              = 44,  /* , */
        kMINUS              = 45,  /* - */
        kPERIOD             = 46,  /* . */
        kSLASH              = 47,  /* / */
        k0                  = 48,
        k1                  = 49,
        k2                  = 50,
        k3                  = 51,
        k4                  = 52,
        k5                  = 53,
        k6                  = 54,
        k7                  = 55,
        k8                  = 56,
        k9                  = 57,
        kSEMICOLON          = 59,  /* ; */
        kEQUAL              = 61,  /* = */
        kA                  = 65,
        kB                  = 66,
        kC                  = 67,
        kD                  = 68,
        kE                  = 69,
        kF                  = 70,
        kG                  = 71,
        kH                  = 72,
        kI                  = 73,
        kJ                  = 74,
        kK                  = 75,
        kL                  = 76,
        kM                  = 77,
        kN                  = 78,
        kO                  = 79,
        kP                  = 80,
        kQ                  = 81,
        kR                  = 82,
        kS                  = 83,
        kT                  = 84,
        kU                  = 85,
        kV                  = 86,
        kW                  = 87,
        kX                  = 88,
        kY                  = 89,
        kZ                  = 90,
        kLEFT_BRACKET       = 91,  /* [ */
        kBACKSLASH          = 92,  /* \ */
        kRIGHT_BRACKET      = 93,  /* ] */
        kGRAVE_ACCENT       = 96, /* ` */
        kWORLD_1            = 161, /* non-US #1 */
        kWORLD_2            = 162, /* non-US #2 */
                               
        /* Function keys */ 
        kESCAPE             = 256,
        kENTER              = 257,
        kTAB                = 258,
        kBACKSPACE          = 259,
        kINSERT             = 260,
        kDELETE             = 261,
        kRIGHT              = 262,
        kLEFT               = 263,
        kDOWN               = 264,
        kUP                 = 265,
        kPAGE_UP            = 266,
        kPAGE_DOWN          = 267,
        kHOME               = 268,
        kEND                = 269,
        kCAPS_LOCK          = 280,
        kSCROLL_LOCK        = 281,
        kNUM_LOCK           = 282,
        kPRINT_SCREEN       = 283,
        kPAUSE              = 284,
        kF1                 = 290,
        kF2                 = 291,
        kF3                 = 292,
        kF4                 = 293,
        kF5                 = 294,
        kF6                 = 295,
        kF7                 = 296,
        kF8                 = 297,
        kF9                 = 298,
        kF10                = 299,
        kF11                = 300,
        kF12                = 301,
        kF13                = 302,
        kF14                = 303,
        kF15                = 304,
        kF16                = 305,
        kF17                = 306,
        kF18                = 307,
        kF19                = 308,
        kF20                = 309,
        kF21                = 310,
        kF22                = 311,
        kF23                = 312,
        kF24                = 313,
        kF25                = 314,
        kKP_0               = 320,
        kKP_1               = 321,
        kKP_2               = 322,
        kKP_3               = 323,
        kKP_4               = 324,
        kKP_5               = 325,
        kKP_6               = 326,
        kKP_7               = 327,
        kKP_8               = 328,
        kKP_9               = 329,
        kKP_DECIMAL         = 330,
        kKP_DIVIDE          = 331,
        kKP_MULTIPLY        = 332,
        kKP_SUBTRACT        = 333,
        kKP_ADD             = 334,
        kKP_ENTER           = 335,
        kKP_EQUAL           = 336,
        kLEFT_SHIFT         = 340,
        kLEFT_CONTROL       = 341,
        kLEFT_ALT           = 342,
        kLEFT_SUPER         = 343,
        kRIGHT_SHIFT        = 344,
        kRIGHT_CONTROL      = 345,
        kRIGHT_ALT          = 346,
        kRIGHT_SUPER        = 347,
        kMENU               = 348,
    }

    /*
        enum class that represent the mouse button
    */
    public enum mouse
    {
        kMOUSE_BUTTON_LEFT      = 0,
        kMOUSE_BUTTON_RIGHT     = 1,
        kMOUSE_BUTTON_MIDDLE    = 2,
    }

    public static class inputType
    {
        static inputType()
        {
            foreach (keycodeType key in Enum.GetValues(typeof(keycodeType)))
            {
                keyClicked[key] = false;
            }
        }
        public static void getCurMousePos(out vector2DType mousePos)
        {
            internalCall.getSceneMousePosition(out mousePos);
        }

        public static bool isMousePressed(mouse button)
        {
            return internalCall.isMousePressed((int)button);
        }
        public static bool isMouseReleased(mouse button)
        {
            return internalCall.isMouseReleased((int)button);
        }
        public static bool isMouseClicked(mouse button)
        {
            #region Left mouse
            switch (button)
            {
                case mouse.kMOUSE_BUTTON_LEFT:
                    if (isMousePressed(mouse.kMOUSE_BUTTON_LEFT) && !leftMouseCLicked) {
                        leftMouseCLicked = true;
                        return true;
                    }
                    if (isMouseReleased(mouse.kMOUSE_BUTTON_LEFT) && leftMouseCLicked)
                    {
                        leftMouseCLicked = false;
                    }
                    return false;
                case mouse.kMOUSE_BUTTON_RIGHT:
                    return false;
                default: return false;
            }
            #endregion

        }
        public static void mouseScroll(out double xOffset, out double yOffset)
        {
            internalCall.mouseScroll(out xOffset, out yOffset);
        }
        public static void resetMouseScroll()
        {
            internalCall.resetMouseScroll();
        }
        public static bool isKeyDown(keycodeType button)
        {
            return internalCall.isKeyDown((int)button);
        }
        public static bool isKeyPressed(keycodeType button)
        {
            return internalCall.isKeyPressed((int)button);
        }
        public static bool isKeyReleased(keycodeType button)
        {
            return internalCall.isKeyReleased((int)button);
        }
        public static bool isKeyClicked(keycodeType button)
        {
            if (isKeyPressed(button) && !keyClicked[button])
            {
                keyClicked[button] = true;
                return true;
            }
            if (isKeyReleased(button) && keyClicked[button])
            {
                keyClicked[button] = false;
            }
            return false;
        }

        private static bool leftMouseCLicked = false;
        private static Dictionary<keycodeType, bool> keyClicked = new Dictionary<keycodeType, bool>();
    }
}
