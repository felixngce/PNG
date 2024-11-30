using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class testObject : entityType
    {
        private positionComponentType objectPos;

        entityType[] entities;

        void onCreate()
        {
            objectPos = getComponent<positionComponentType>();
            getReferencedEntities(ref entities);
        }

        void onUpdate(double dt)
        {
            //get current translation
            objectPos = getComponent<positionComponentType>();
            //change the translation 
            vector2DType posVector = objectPos.pos;
            if (inputType.isKeyPressed(keycodeType.kW)) posVector.y -= 100f * (float)dt;
            if (inputType.isKeyPressed(keycodeType.kA)) posVector.x -= 100f * (float)dt;
            if (inputType.isKeyPressed(keycodeType.kS)) posVector.y += 100f * (float)dt;
            if (inputType.isKeyPressed(keycodeType.kD)) posVector.x += 100f * (float)dt;

            if (inputType.isKeyPressed(keycodeType.kE))
            {
                entityType otherEntity = factoryType.loadPrefab("Prefab");
                otherEntity.getComponent<positionComponentType>();
            }
            //pass back the updated pos
            objectPos.pos = posVector;

            

            //if (objectPos.pos.x > entities[1].getComponent<positionComponentType>().pos.x)
            //{
            //    positionComponentType entities1Pos = entities[1].getComponent<positionComponentType>();
            //    vector2DType posVector1 = entities1Pos.pos;
            //    posVector1.x -= 400f * (float)dt;
            //    entities1Pos.pos = posVector1;
            //}


        }
    }
}
