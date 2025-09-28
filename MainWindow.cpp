#include "MainWindow.h"
#include "NTQQCleaner.h"
#include "imgui.h"
bool MainWindow::MainWindow_IsInit = false;
void MainWindow::RenderMainWindow() {
       

    ImGui::SetNextWindowSize(ImVec2(MAIN_WINDOW_WIDTH, MAIN_WINDOW_HEIGHT));
   
    ImGui::Begin("Another Window", &NTQQCleaner::running,ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoBackground); {

    ImGui::Text("Hello from another window!");
       if (ImGui::Button("Close Me"))
           NTQQCleaner::running = false;
    }

    ImGui::End();
    

}
