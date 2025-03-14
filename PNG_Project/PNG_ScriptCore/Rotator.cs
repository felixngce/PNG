using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class Rotator : entityType
    {
        private float rotationSpeed = 0.16f;
        private xformComponentType transform;

        void onCreate()
        {
            transform = getComponent<xformComponentType>();
        }

        void onUpdate(double dt)
        {
            // Rotation
            xFormType tileTransform = transform.transform;
            tileTransform.rotation += rotationSpeed * (float)dt;
            transform.transform = tileTransform;
            
        }
    }
}

