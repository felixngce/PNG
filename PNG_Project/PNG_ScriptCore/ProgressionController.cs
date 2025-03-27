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
            string stagesFilePath = "../Extern/Scripts/Progression/" + stage + ".txt";
            File.WriteAllLines(stagesFilePath, allStages[stage].Select(status => status.ToString()));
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
            addNewStage("Tutorial", 1);
            addNewStage("Libra", 8);
            addNewStage("Gemini", 12);
            Console.WriteLine("Contructed");
        }

        private void addNewStage(string stageName, int numberOfLevel)
        {
            allStages[stageName] = new levelstatus[numberOfLevel];
            //init the array by reading the text file
            string stagesFilePath = "../Extern/Scripts/Progression/" + stageName + ".txt";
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
                Console.WriteLine("${stageName} created");
                for (int i = 0; i < numberOfLevel; ++i)
                {
                    allStages[stageName][i] = levelstatus.kIncomplete;
                }
                File.WriteAllLines(stagesFilePath, allStages[stageName].Select(status => status.ToString()));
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
            { "Gemini", 12 },
           // { "Aquarius", 5 }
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

        private static ProgressionController instance;
        private Dictionary<string, levelstatus[]> allStages = new Dictionary<string, levelstatus[]>();
        private gameLevelType gameLevel = new gameLevelType();
    }
}
