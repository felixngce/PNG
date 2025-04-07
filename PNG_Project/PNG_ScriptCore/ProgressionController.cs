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

            Console.WriteLine("updateProgression() called!\n" + Environment.StackTrace);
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

            allStages[stage][level] = levelstatus.kCompleted;
  
            UnlockLevels(stage, level);
            // unlock next level
            if (level + 1 < allStages[stage].Count() && allStages[stage][level + 1] == levelstatus.kUnavailable)
            {
                allStages[stage][level + 1] = levelstatus.kIncomplete;

            }
            CheckConditionalUnlocks();

            //write to the text
            //string stagesFilePath = "../Extern/Scripts/Progression/" + stage + ".txt";
            string thisPath = Directory.GetCurrentDirectory();
            thisPath = thisPath.Replace("PNG_Project\\PNG_Project", "PNG_Project");
            thisPath = thisPath.Replace("Game\\Runtime-x64", "");

            updateRoaming(stage, thisPath);
        }
        public void ResetProgression()
        {

            string stagesFilePath = null;
            foreach (var stage in stageLevelCount.Keys)
            {
                string FilePath = "/Extern/Scripts/Progression/" + stage + ".txt";

                string newFilePath = Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData);
                stagesFilePath = newFilePath + "/Libra" + FilePath;
                string stagesDirPath = newFilePath + "/Libra" + "/Extern/Scripts/Progression/";
                ProgressionController.Instance.allStages[stage][0] = levelstatus.kIncomplete;
                for (int i = 1; i < stageLevelCount[stage]; i++)
                {
                    ProgressionController.Instance.allStages[stage][i] = levelstatus.kUnavailable;
                }
            }
            // Reset the text files
            foreach (var stage in stageLevelCount.Keys)
            {
                //string stagesFilePath = "../Extern/Scripts/Progression/" + stage + ".txt";
                File.WriteAllLines(stagesFilePath, ProgressionController.Instance.allStages[stage].Select(status => status.ToString()));
            }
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
            addNewStage("Gemini", 8);
            addNewStage("Aquarius", 8);
            addNewStage("Bonus", 3);
        }

        private void addNewStage(string stageName, int numberOfLevel)
        {
            allStages[stageName] = new levelstatus[numberOfLevel];
            //init the array by reading the text file
            string path = "/Extern/Scripts/Progression/" + stageName + ".txt";
            string thisPath = Directory.GetCurrentDirectory();

            thisPath = thisPath.Replace("PNG_Project\\PNG_Project", "PNG_Project");
            thisPath = thisPath.Replace("Game\\Runtime-x64", "");
            string oldPath = thisPath + path;
            //string stagesFilePath = System.IO.Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData), "Libra", path);
            string newFilePath = //Environment.ExpandEnvironmentVariables("%appdata%");
                Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData);
            string stagesFilePath = newFilePath + "/Libra" + path;
            string stagesDirPath = newFilePath + "/Libra" + "/Extern/Scripts/Progression/";

            //If exist, read the file data into the array

            if (File.Exists(stagesFilePath))
            {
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


        public static bool AreAllLevelsCompleted(string stage, int totalLevels)
        {
            for (int i = 1; i <= totalLevels; i++)
            {
                levelstatus status = ProgressionController.Instance.getLevelStatus(stage, i);
                if (status != levelstatus.kCompleted)
                    return false; // As soon as one is not completed, return false
            }
            return true; // All are completed
        }

        public static readonly Dictionary<string, int> stageLevelCount = new Dictionary<string, int>()
        {
            { "Libra", 8 },
            { "Gemini", 8 },
            { "Aquarius", 8 },
            { "Bonus", 3 }
        };

        public static int GetUnlockedStageCount()
        {
            int count = 1;

            foreach (var kvp in stageLevelCount)
            {
                if (AreAllLevelsCompleted(kvp.Key, kvp.Value))
                    count++;
            }

            return count;

        }

        public static int GetCompletedLevelCount(string stage, int totalLevels)
        {
            int completedLevelsCount = 0;
            for (int i = 1; i <= totalLevels+1; i++)
            {
                levelstatus status = ProgressionController.Instance.getLevelStatus(stage, i);
                if (status == levelstatus.kCompleted)
                    completedLevelsCount++;
                else
                {
                    continue;
                }
            }
            return completedLevelsCount; // All are completed
 
        }

        public void ResetProgression()
        {
            foreach (var stage in stageLevelCount.Keys)
            {
                ProgressionController.Instance.allStages[stage][0] = levelstatus.kIncomplete;
                for (int i = 1; i < stageLevelCount[stage]; i++)
                {
                    ProgressionController.Instance.allStages[stage][i] = levelstatus.kUnavailable;
                }
            }
            // Reset the text files
            foreach (var stage in stageLevelCount.Keys)
            {
                string stagesFilePath = "../Extern/Scripts/Progression/" + stage + ".txt";
                File.WriteAllLines(stagesFilePath, ProgressionController.Instance.allStages[stage].Select(status => status.ToString()));
            }
        }

        void UnlockLevels(string completedStage, int completedLevel)
        {

            string key = $"{completedStage}:{completedLevel+1}";
            if (levelUnlockMap.ContainsKey(key))
            {
                Console.Write("For loop unlockLevels: " + completedLevel+1); 

                foreach (var (targetStage, targetLevel) in levelUnlockMap[key])
                {
                    Console.Write("I AM A FORLOOP " + targetLevel);
                    if (allStages.ContainsKey(targetStage) &&
                        targetLevel < allStages[targetStage].Length &&
                        allStages[targetStage][targetLevel-1] == levelstatus.kUnavailable)
                    {
                        allStages[targetStage][targetLevel-1] = levelstatus.kIncomplete;
                    }
                }
            }
        }

        // Dictionary format: ("StageName:Level") -> List of levels to unlock
        Dictionary<string, List<(string stage, int level)>> levelUnlockMap = new Dictionary<string, List<(string, int)>>()
        {
            { "Libra:3", new List<(string, int)>{ ("Libra", 4), ("Libra", 5)} },  // Completing Stage1 Level 2 unlocks Stage2 Level 0 and Stage1 Level 4
            { "Aquarius:3", new List<(string, int)>{ ("Aquarius", 4), ("Aquarius", 5)} },  // Completing Stage1 Level 2 unlocks Stage2 Level 0 and Stage1 Level 4
            //{ "Libra:3", new List<(string, int)>{ ("Libra", 5)} },
        };


        void CheckConditionalUnlocks()
        {
            foreach (var (stageToUnlock, levelToUnlock, requiredStage, requiredLevels) in conditionalUnlocks)
            {
                // Check if the unlock target exists and is still locked
                if (!allStages.ContainsKey(stageToUnlock) ||    
                    levelToUnlock >= allStages[stageToUnlock].Length)
                {
                    Console.WriteLine($"[Skip] {stageToUnlock} or level index {levelToUnlock} is invalid.");
                    continue;
                }
                Console.WriteLine($"Current status of stage to unlock: {stageToUnlock} level: {levelToUnlock}: {allStages[stageToUnlock][levelToUnlock]}");

                if (allStages[stageToUnlock][levelToUnlock ] != levelstatus.kUnavailable)
                {
                    Console.WriteLine($"[Skip] {stageToUnlock} level {levelToUnlock} is not locked (status: {allStages[stageToUnlock][levelToUnlock]}).");
                    continue;
                }

                // Check if all required levels are completed
                bool allCompleted = true;
                foreach (int lvl in requiredLevels)
                {
                    if (lvl >= allStages[requiredStage].Length || allStages[requiredStage][lvl - 1] != levelstatus.kCompleted)
                    {
                        allCompleted = false;
                        Console.WriteLine($"[Fail] Required level {lvl} in {requiredStage} is not completed.");
                    }
                }

                // Unlock if all required levels are done
                if (allCompleted)
                {
                    allStages[stageToUnlock][levelToUnlock - 1] = levelstatus.kIncomplete;
                    Console.WriteLine($"[ConditionalUnlocks] Unlocked {stageToUnlock} level {levelToUnlock}!");
                }
                else
                {
                    allStages[stageToUnlock][levelToUnlock - 1] = levelstatus.kUnavailable;
                }
            }

        }
        List<(string stageToUnlock, int levelToUnlock, string requiredStage, int[] requiredLevels)> conditionalUnlocks =
        new List<(string, int, string, int[])>
        {
            // Only unlock Stage1 level 6 if Stage1 levels 4 and 5 are completed
            ("Libra", 6, "Libra", new int[] { 4, 5 }),
            ("Aquarius", 7, "Aquarius", new int[] { 4, 6 })
        };
        
        private static ProgressionController instance;
        //!!Note: levelstatus array start from 0, so index 0 is level 1, index 1 is level 2 etc..
        private Dictionary<string, levelstatus[]> allStages = new Dictionary<string, levelstatus[]>();
        private gameLevelType gameLevel = new gameLevelType();
    }
}
