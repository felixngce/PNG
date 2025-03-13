Read Me File for Stages progression log:

File Name represent the stage Name
Each Line represent the status of the current progression(Line 1 mean first level)

For example: If Line 2 in Libra.txt is kCompleted, it means player have completed the 2nd level of Libra.

3 Status for Level Status:
- kCompleted
- kIncomplete
- kUnavailable (Default Value)

When adding new stages/Changing stage name or number of level:
Developer need not to create file here(Create automatically if not created), but developer must:
1. Add newStage function accordingly(At ProgrssionController.cs -> ProgressionController() Constructor
2. In the respective level file (Libra1.cs, Libra2.cs etc). Ensure to have setCurrentLevel() of progressionController

Right now there is no reset of progression. See how first:)