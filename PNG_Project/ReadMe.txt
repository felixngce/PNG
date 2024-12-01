Game Title: Libra
Module Code: csd2400f24-csd2401f24-uxg2400f24-daa2402f24



Milestone: 3



Team: Pain No Gain
Members:
* NG Felix Chin Ee (Programmer: Graphics), 			      f.ng@digipen.edu
* PEH Jun Wei Gabriel (Programmer: Engine), 			      peh.j@digipen.edu
* SOO En Serene (Programmer: Debug / Logger), 		              s.enserene@digipen.edu
* TAY Hui Shi Sherrayne Chloe (Programmer: Math / Input / Event),     tay.h@digipen.edu
* YU XiaoTing (Programmer: Math /  Physics / Collision), 	      xiaoting.yu@digipen.edu
* YUEN Harriman (Tech Lead:  Architecture), 			      harriman.yuen@digipen.edu
* GAN Kah Loke (Product Manager), 				      g.kahloke@digipen.edu
* YEO Yi Jia (Art Lead / Design), 				      y.yijia@digipen.edu
                	
All content © 2024 DigiPen Institute of Technology Singapore. All rights reserved.
    
======================================================================
GAME CONCEPT
The core concept of the game features a 2D symmetry puzzle game where 
players will drag & drop tiles with special abilities onto boards to
match the puzzles.

======================================================================
CUSTOM DEMO INPUT AND USAGE
Uses IMGUI to:
- generate objects

> 'add game object' to spawn randomize quads
- background
> hover over to select the background color picker.
> add texture to the background using the checkbox.

- debugging window
> 'select object', object0 to object3 represents the white grid.
> 'select object', object4 onwards are moveable shapes that you have spawned.
> 'select object', click on the object[id] to control induvial movement of the game objects.

- print output text for math functions
> 'matrix tests (temporary)' , expand it to show the output for the matrix functions test.

Use wasd to move the object in the window and it will snap to the 4 squares.

