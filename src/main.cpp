#include <iostream>
#include <ik/ik.h>
#include <cmath>

int main() {
    std::cout << "Initializing IK library..." << std::endl;
    
    // Create a solver using the FABRIK algorithm
    struct ik_solver_t* solver = ik.solver.create(IK_FABRIK);
    
    if (!solver) {
        std::cout << "Failed to create IK solver" << std::endl;
        return 1;
    }
    
    std::cout << "IK Solver created successfully!" << std::endl;
    
    // Increase solver iterations and adjust tolerance
    solver->max_iterations = 100;  // Default is usually 20
    solver->tolerance = 0.01;      // Allow small error margin
    
    // Create a simple 3-link structure
    struct ik_node_t* root = solver->node->create(0);
    struct ik_node_t* child1 = solver->node->create_child(root, 1);
    struct ik_node_t* child2 = solver->node->create_child(child1, 2);
    struct ik_node_t* child3 = solver->node->create_child(child2, 3);
    
    // Set node positions - creating a chain extending in Y direction
    // Each segment is 10 units long
    child1->position = ik.vec3.vec3(0, 10, 0);
    child2->position = ik.vec3.vec3(0, 10, 0);
    child3->position = ik.vec3.vec3(0, 10, 0);
    
    std::cout << "Created 3-link chain, total length: 30 units" << std::endl;
    std::cout << "Max iterations: " << solver->max_iterations << std::endl;
    std::cout << "Tolerance: " << solver->tolerance << std::endl;
    
    // Attach an effector at the end
    struct ik_effector_t* eff = solver->effector->create();
    solver->effector->attach(eff, child3);
    
    // Set a target position that's within reach
    eff->target_position = ik.vec3.vec3(5, 20, 0);
    
    std::cout << "Target position: (5, 20, 0)" << std::endl;
    
    // Assign our tree to the solver and rebuild
    ik.solver.set_tree(solver, root);
    ik.solver.rebuild(solver);
    
    std::cout << "Solving IK..." << std::endl;
    int result = ik.solver.solve(solver);
    
    if (result == 0) {
        std::cout << "✓ IK solved successfully!" << std::endl;
        
        // Print all link positions
        std::cout << "\nFinal positions:" << std::endl;
        std::cout << "  Root: (" << root->position.x << ", " 
                  << root->position.y << ", " << root->position.z << ")" << std::endl;
        std::cout << "  Child1: (" << child1->position.x << ", " 
                  << child1->position.y << ", " << child1->position.z << ")" << std::endl;
        std::cout << "  Child2: (" << child2->position.x << ", " 
                  << child2->position.y << ", " << child2->position.z << ")" << std::endl;
        std::cout << "  Child3 (end effector): (" << child3->position.x << ", " 
                  << child3->position.y << ", " << child3->position.z << ")" << std::endl;
    } else {
        std::cout << "✗ IK solving failed with error code: " << result << std::endl;
        std::cout << "  This might mean the target is out of reach or the solver needs more iterations" << std::endl;
        
        // Show how close we got
        std::cout << "\nCurrent positions (closest attempt):" << std::endl;
        std::cout << "  Root: (" << root->position.x << ", " 
                  << root->position.y << ", " << root->position.z << ")" << std::endl;
        std::cout << "  Child1: (" << child1->position.x << ", " 
                  << child1->position.y << ", " << child1->position.z << ")" << std::endl;
        std::cout << "  Child2: (" << child2->position.x << ", " 
                  << child2->position.y << ", " << child2->position.z << ")" << std::endl;
        std::cout << "  Child3: (" << child3->position.x << ", " 
                  << child3->position.y << ", " << child3->position.z << ")" << std::endl;
        
        // Calculate distance to target
        float dx = child3->position.x - eff->target_position.x;
        float dy = child3->position.y - eff->target_position.y;
        float dz = child3->position.z - eff->target_position.z;
        float distance = sqrt(dx*dx + dy*dy + dz*dz);
        std::cout << "\nDistance from target: " << distance << " units" << std::endl;
    }
    
    // Clean up
    ik.solver.destroy(solver);
    
    return 0;
}


