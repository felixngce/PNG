using System;
using System.IO;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal static class fileType
    {
        //Without extension
        static string readFile(string fileName)
        {
            string fullpath = "../Extern/Scripts/Level/" + fileName + ".txt";

            return File.ReadAllText(fullpath);
        }
    }
}
