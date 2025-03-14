/* Start Header
*****************************************************************/
/*!
\file   Entity.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par    harriman.yuen@digipen.edu
\date   Nov 29, 2024
\brief  This contains definition of the Entity and its related function

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using static png.entityType;

namespace png
{
    /*
        entityType is the wrapper class of the entityID which represent the the entity
     */
    public class entityType
    {
        internal entityType()
        {
            entityID = 0;
        }
        internal entityType(ulong newEntityID)
        {
            entityID = newEntityID;
        }

        public readonly ulong entityID;

        public static explicit operator entityType(ulong entityID)
        {
            return new entityType(entityID);
        }

        /*
         \brief
            Check whether this entity have the component
            T is different baseComponentType
        \return
            True if entity consist of the component
         */
        public bool hasComponent<T>() where T : baseComponentType, new()
        {
            Type componentType = typeof(T);
            return internalCall.entityHasComponent(entityID, componentType);
        }

        /*
         \brief
            get the data of the specific component
            T is different baseComponentType
        \return
            data if entity consist of the component
            and null if there is no component in the entity
         */
        public T getComponent<T>() where T : baseComponentType, new()
        {
            if (!hasComponent<T>())
                return null;
            else
            {
                return new T() { entity = this };
            }
        }
        /*
        \brief
            Use this to get an array of other referenced entity. Referenced entity needed to be added using the level editor beforehand.
            Then call this function to get instances of other entities.
        \param [out] entities
            pointer to the array of entityType. Empty array can be passed inside the function. Array will be resized and constructed with
            the referenced entities. Result will be updated back to the parameter
        */
        public void getReferencedEntities(ref entityType[] entities)
        {
            int entityCount = (int)getEntitiesSize();
            Console.WriteLine("Entity Count: " + entityCount);

            Array.Resize(ref entities, (int)getEntitiesSize());

            for (int i = 0; i < entities.Length; i++)
            {
                entities[i] = new entityType(internalCall.getReferencedEntity(entityID, i));
                Console.WriteLine($"Entity at {i}: " + entities[i].entityID);
            }
        }

        /*
        \brief
            To get the number of referenced entities
        \return
            the number of referenced entities
        */
        protected ulong getEntitiesSize()
        {
            return internalCall.getReferencedEntitySize(entityID);
        }

        public void getTextureSize(out vector2DType texSize)
        {
            if (!hasComponent<textureComponentType>())
            {
                texSize = new vector2DType();
            }
            else
            {
                internalCall.getTextureSize(entityID, out texSize);
            }
        }
    }
}
