#include "repx.hpp"

int main() {
    RepX repx;

    // Create Workflow
    auto createdProj = repx.project.create(Context::Ledger::Project_Create{
        ._01_project_name = "",
        ._02_project_description = "",
        ._03_owner_name = ""
    });

    
    // Open Workflow
    auto mode = repx.project.detectMode("PATH");

    if(mode == Mode::STANDARD) {
        auto mySProj = repx.project.open(Context::Standard::Project_Open{
            ._01_path = ""
        });

        mySProj;
    } else if (mode == Mode::LEDGER) {
        auto myLProj = repx.project.open(Context::Ledger::Project_Open{
            ._01_path = ""
        });

        myLProj;
    }
}