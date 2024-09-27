//Set to be the entry point of the engine for now
#include "Engine.h"

#include <iostream>
#include <thread>
#include <chrono>
#include <exception>

using namespace png;

int main() {
    try{

        engineType coreEngine{};

        if (!coreEngine.init()) {
            //Debug for fail init
            std::cout << "init fail" << std::endl;
        }
 
        /* Loop until the user closes the window */
        while (coreEngine.engineRunning())
        {
            //Start time of game loop, Ensure always at the top
            double startTime = glfwGetTime();
        
            coreEngine.run();

            //End Time of Game loop. Always at the bottom
            double endTime = glfwGetTime();
            double elapsedTime = endTime - startTime;
            if (elapsedTime < coreEngine.targetFrameTime) {
                double sleepTime = coreEngine.targetFrameTime - elapsedTime;
                std::this_thread::sleep_for(std::chrono::duration<double>(sleepTime));
            }
        }

        coreEngine.unload();


        glfwTerminate();
        return 0;
    }
    catch(const std::runtime_error& e){
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        std::string s = e.what();
        // Write to the file
        MyLogger << s;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }

    catch (const std::out_of_range& e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        std::string s = e.what();
        // Write to the file
        MyLogger << s;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const std::exception& e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        std::string s = e.what();

        // Write to the file
        MyLogger << s;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const int& e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        
        // Write to the file
        MyLogger << e;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const char* e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        // Write to the file
        MyLogger << e;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    catch (const std::string& e) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);
        // Write to the file
        MyLogger << e;
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }

    catch (...) {
        // Create and open a text file
        std::ofstream MyLogger("Logs.txt", std::ios_base::app);

        // Write to the file
        MyLogger << "Unknown System Error";
        MyLogger << std::endl;

        // Close the file
        MyLogger.close();
    }
    
 //   return 0;
}