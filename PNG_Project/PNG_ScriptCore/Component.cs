/* Start Header
*****************************************************************/
/*!
\file   Component.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par    harriman.yuen@digipen.edu
\date   Nov 29, 2024
\brief  This contains definition of the component Type 

Copyright (C) 2024 DigiPen Institute of Technology.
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
    public abstract class baseComponentType
    {
        public entityType entity { get; set; }
    }


    public struct posType
    {
        public vector2DType position;
        public ulong layer;

    }

    public class positionComponentType : baseComponentType
    {
        public posType pos
        {
            get
            {
                internalCall.positionComponentGetData(entity.entityID, out posType position);
                return position;
            }
            set
            {
                internalCall.positionComponenSetData(entity.entityID, ref value);
            }
        }
    }

    public struct xFormType
    {
        public vector2DType scale;
        public float rotation;
    }

    public class xformComponentType : baseComponentType
    {
        public xFormType transform
        {
            get
            {
                internalCall.xformComponentGetData(entity.entityID, out xFormType transform);
                return transform;
            }
            set
            {
                internalCall.xformComponentSetData(entity.entityID, ref value);
            }
        }
    }

    public struct colorType
    {
        public float r,g,b,a;
    }

    public class colorComponentType : baseComponentType
    {
        public colorType color
        {
            get
            {
                internalCall.colorComponentGetData(entity.entityID, out colorType color);
                return color;
            }
            set
            {
                internalCall.colorComponentSetData(entity.entityID, ref value);
            }
        }
    }

    public struct velocityType
    {
        public vector2DType velocity;
    }

    public class velocityComponentType : baseComponentType
    {
        public velocityType velocity
        {
            get
            {
                internalCall.velocityComponentGetData(entity.entityID, out velocityType velocity);
                return velocity;
            }
            set
            {
                internalCall.velocityComponentSetData(entity.entityID, ref value);
            }
        }
    }

    //public struct audioType
    //{
    //    public string audioName;
    //    public string type;
    //    public float volume;
    //    public bool isPlaying;
    //}

    //public class audioComponentType : baseComponentType
    //{
    //    public audioType audio
    //    {
    //        get
    //        {
    //            internalCall.audioComponentGetData(entity.entityID, out audioType audio);
    //            return audio;
    //        }
    //        set
    //        {
    //            internalCall.audioComponentSetData(entity.entityID, ref value);
    //        }
    //    }
    //}

    public struct textureType
    {
        public string textureName;
    }

    public class textureComponentType : baseComponentType
    {
        public textureType texture
        {
            get
            {
                internalCall.textureComponentGetData(entity.entityID, out textureType texture);
                return texture;
            }
            set
            {
                internalCall.textureComponentSetData(entity.entityID, ref value);
            }
        }
    }


    public struct textType
    {
        public string textName;
    }

    public class textComponentType : baseComponentType
    {
        public textType text
        {
            get
            {
                internalCall.textComponentGetData(entity.entityID, out textType text);
                return text;
            }
            set
            {
                internalCall.textComponentSetData(entity.entityID, ref value);
            }
        }
    }

    public struct animatorType
    {
        public string controllerName;
        public bool toPlay;
    }

    public class animatorComponentType : baseComponentType
    {
        public animatorType animator
        {
            get
            {
                internalCall.animatorComponentGetData(entity.entityID, out animatorType animator);
                return animator;
            }
            set
            {
                internalCall.animatorComponentSetData(entity.entityID, ref value);            
            }
        }
    }


    public struct spriteSheetType
    {
        public string spriteSheetName;
        public bool hasEnded;
        public int ssID;
    }

    public class spriteSheetComponentType : baseComponentType
    {
        public spriteSheetType spriteSheet
        {
            get
            {
                internalCall.spriteSheetComponentGetData(entity.entityID, out spriteSheetType ss);
                return ss;
            }
            set
            {
                internalCall.spriteSheetComponenSetData(entity.entityID, ref value);
            }
        }
    }


    }
