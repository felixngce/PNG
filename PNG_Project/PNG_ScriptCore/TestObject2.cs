using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class testObject2 : entityType
    {
        private xformComponentType xFormComponent;

        void onCreate()
        {
            xFormComponent = getComponent<xformComponentType>();
        }

        void onUpdate(double dt)
        {
            entityType entity = new entityType(3);
            positionComponentType otherObjPos = entity.getComponent<positionComponentType>();
            vector2DType pos;
            internalCall.getSceneMousePosition(out pos);
            //get current xForm
            xFormType transform = xFormComponent.transform;
            //change the xForm 
            transform.scale.x += (float)1.0f * (float)dt;
            transform.scale.y += (float)1.0f * (float)dt;
            transform.rotation += (float)1.0f * (float)dt;
            //Pass Back the updated
            xFormComponent.transform = transform;

            entityType[] grid = new entityType[9];
            getReferencedEntities(ref grid);

        }
    }
}
