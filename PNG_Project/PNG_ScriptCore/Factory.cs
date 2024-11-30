using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public static class factoryType
    {
        public static entityType loadPrefab(string prefabName)
        {
            return new entityType(internalCall.loadPrefab(prefabName));
        }
    }
}
