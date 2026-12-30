#include "Model/Model.h"

#include <iostream>
#include <utility>

int main()
{
    HGFEM::ModelInput input;
    input.nodes = {{10, 0, 0, 0}, {25, 5, 0, -0.5}, {90, 10, 0, 0}};
    input.materials = {{1, 7.0e10, 2700}};
    input.sections = {{1, 3.0e-4}};
    input.cables = {{101, 10, 25, 1, 1, 5.02}, {102, 25, 90, 1, 1, 5.02}};

    const HGFEM::Model model(std::move(input));
    std::cout << "Validated " << model.Nodes().size() << " nodes and "
              << model.Cables().size() << " cables.\n";
    for (const auto& cable : model.Cables())
    {
        std::cout << "Cable " << cable.id << ": " << model.Nodes()[cable.nodeI].id
                  << " -> " << model.Nodes()[cable.nodeJ].id
                  << ", unstressed length = " << cable.unstressedLength << " m\n";
    }
}
