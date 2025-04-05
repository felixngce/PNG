/* Start Header
*****************************************************************/
/*!
\file   ProgressionController.cs
\author Gan Kah Loke, g.kahloke, 2303193

\par	g.kahloke@digipen.edu

\date   Mar 10, 2025
\brief  this is cs for the progression controller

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
using System.IO;
using System.Security.Cryptography.X509Certificates;

namespace png
{
    enum levelstatus
    {
        kIncomplete,
        kCompleted,
        kUnavailable,
    }
    class gameLevelType
    {
        public string stage;
        public int level;
    }
    internal class ProgressionController
    {
        //set the current level into this progression controller
        //stage is "Libra", "Gemini" etc..
        //Level is starting from 1
        public void setCurrentLevel(string stage, int level)
        {
            gameLevel.stage = stage;
            gameLevel.level = level - 1;
        }
        //Call when completed level
        //Update the internal array
        //Update the txt file

        public void copyToRoam(string stage, string originalPath)
        {
            string FilePath = "/Extern/Scripts/Progression/" + stage + ".txt";

            //string stagesFilePath = System.IO.Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData), "Libra", FilePath);
            string newFilePath = //Environment.ExpandEnvironmentVariables("%appdata%");
                Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData);
            string stagesFilePath = newFilePath + "/Libra" + FilePath;
            string stagesDirPath = newFilePath + "/Libra" + "/Extern/Scripts/Progression/";

            Console.WriteLine("RAN");
            if (!Directory.Exists(stagesFilePath))
            {
                /*
                Console.WriteLine("EXISTS");
                File.WriteAllLines(stagesFilePath, allStages[stage].Select(status => status.ToString()));*/
                string originalPathName = originalPath + FilePath;
                FileInfo fi = new FileInfo(stagesFilePath);
                DirectoryInfo dir = new DirectoryInfo(stagesDirPath);
                if (!dir.Exists)
                {
                    dir.Create();
                }

                if (!fi.Exists)
                {
                    File.Copy(originalPathName, stagesFilePath);

                }
            }//else file already exists, nothing to do
        }
        public void updateRoaming(string stage, string originalPath)
        {
            string FilePath = "/Extern/Scripts/Progression/" + stage + ".txt";

            string newFilePath = Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData);
            string stagesFilePath = newFilePath + "/Libra" + FilePath;
            string stagesDirPath = newFilePath + "/Libra" + "/Extern/Scripts/Progression/";

            if (Directory.Exists(stagesFilePath))
            {
                File.WriteAllLines(stagesFilePath, allStages[stage].Select(status => status.ToString()));
            }
            else
            {
                copyToRoam(stage, originalPath);
                File.WriteAllLines(stagesFilePath, allStages[stage].Select(status => status.ToString()));

            }

        }
        public void updateProgression() {

            if (gameLevel == null)
            {
                Console.WriteLine("Error: gameLevel is null!");
                return;
            }
            string stage = gameLevel.stage;
            int level = gameLevel.level;

            if (string.IsNullOrEmpty(stage))
            {
                Console.WriteLine(gameLevel.stage);
                Console.WriteLine("Error: stage is null or empty!");
                return;
            }
            //Update the array
            if (!allStages.ContainsKey(stage) || level >= allStages[stage].Count()){
                return;
            }
            else
            {
                allStages[stage][level] = levelstatus.kCompleted;

                // Unlock next level
                if (level + 1 < allStages[stage].Length && allStages[stage][level + 1] == levelstatus.kUnavailable)
                {
                    allStages[stage][level + 1] = levelstatus.kIncomplete;
                }
            }
            //write to the text
            //string stagesFilePath = "../Extern/Scripts/Progression/" + stage + ".txt";
            string thisPath = Directory.GetCurrentDirectory();
            thisPath = thisPath.Replace("PNG_Project\\PNG_Project", "PNG_Project");
            thisPath = thisPath.Replace("Runtime-x64", "");

            updateRoaming(stage, thisPath);
        }
        
        //Call in level Select
        //get the levels completed at the array
        //Level is starting from 1
        public levelstatus getLevelStatus(string stage, int level)
        {
            level--;   
            if (!allStages.ContainsKey(stage) || level >= allStages[stage].Count())
            {
                return levelstatus.kUnavailable;
            }

            return allStages[stage][level];
        }

        public static ProgressionController Instance
        {
            get
            {
                if (instance == null)
                {
                    instance = new ProgressionController();
                }
                return instance;
            }
        }

        private ProgressionController()
        {
            addNewStage("Libra", 8);
            addNewStage("Gemini", 12);
        }

        private void addNewStage(string stageName, int numberOfLevel)
        {
            allStages[stageName] = new levelstatus[numberOfLevel];
            //init the array by reading the text file
            string path = "/Extern/Scripts/Progression/" + stageName + ".txt";
            string thisPath = Directory.GetCurrentDirectory();

            thisPath = thisPath.Replace("PNG_Project\\PNG_Project", "PNG_Project");
            thisPath = thisPath.Replace("Runtime-x64", "");
            string oldPath = thisPath + path;
            //string stagesFilePath = System.IO.Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData), "Libra", path);
            string newFilePath = //Environment.ExpandEnvironmentVariables("%appdata%");
                Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData);
            string stagesFilePath = newFilePath + "/Libra" + path;
            string stagesDirPath = newFilePath + "/Libra" + "/Extern/Scripts/Progression/";

            //If exist, read the file data into the array

            if (File.Exists(stagesFilePath))
            {
                Console.WriteLine("${stageName} exists");

                string[] lines = File.ReadAllLines(stagesFilePath);
                for (int i = 0; i < numberOfLevel; ++i)
                {
                    if (Enum.TryParse(lines[i], out levelstatus status))
                    {
                        allStages[stageName][i] = status;
                    }
                    else
                    {
                        allStages[stageName][i] = levelstatus.kUnavailable;
                    }
                }

            }
            //If not create the file the initiize zero
            else
            {
                copyToRoam(stageName, thisPath);
                Console.WriteLine("${stageName} created");
              /*  for (int i = 0; i < numberOfLevel; ++i)
                {
                    allStages[stageName][i] = levelstatus.kUnavailable;
                }
                
*/
                string[] lines = File.ReadAllLines(oldPath);
                for (int i = 0; i < numberOfLevel; ++i)
                {
                    if (Enum.TryParse(lines[i], out levelstatus status))
                    {
                        allStages[stageName][i] = status;
                    }
                    else
                    {
                        allStages[stageName][i] = levelstatus.kUnavailable;
                    }
                }
                File.WriteAllLines(stagesFilePath, allStages[stageName].Select(status => status.ToString()));

                Console.WriteLine("${stageName} initialised");

            }
        }

        private static ProgressionController instance;
        private Dictionary<string, levelstatus[]> allStages = new Dictionary<string, levelstatus[]>();
        private gameLevelType gameLevel = new gameLevelType();
    }
}
