#pragma once

class Tool;

/**
 * @brief Čuva trenutno aktivni alat (tool).
 * * Singleton klasa koja referencira aktivan alat i osigurava 
 * da postoji samo jedna instanca menadžera u sistemu.
 * * @todo Implementirati čuvanje zajedničkih parametara za srodne alate.
 */

class ToolManager {
    private:
        static ToolManager* _instance;
        ToolManager();
        ~ToolManager() = default;

        Tool* _activeTool;

    public:
        static ToolManager* instance();
        ToolManager(const ToolManager& other) = delete;
        ToolManager(ToolManager&& other) = delete;
        ToolManager& operator = (const ToolManager& other) = delete;
        ToolManager& operator = (ToolManager&& other) = delete;

        Tool& activeTool() const;
        void activeTool(Tool* tool);
};
