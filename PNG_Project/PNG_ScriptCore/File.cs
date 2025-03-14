/* Start Header
*****************************************************************/
/*!
\file   File.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par	harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the files

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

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
