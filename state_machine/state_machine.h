#pragma once

#include <iostream>
#define MAX_STATES 8

//Interface?
class IState {
    public:
        //deconstructor
        virtual ~IState() = default;

        //do something on enterance/update
        virtual void enter() {};
        virtual void update() = 0;
        virtual void exit() {};
};

class StateA : public IState {
    public:
        void enter() override {
            std::cout << "Entering State A" << std::endl;
        }

        void update() override {
            std::cout << "State A Update" << std::endl;
        }

        void exit() override {
            std::cout << "Exiting State A" << std::endl;
        }

};

//Finite State Machine that holds a stack of states
class FSM {
    public:
        explicit FSM() {
            top = 0;
        };

        bool push(IState* new_state) {
            if (new_state == nullptr) {
                std::cerr << "State is a null pointer";
                return false;
            }

            stack[top] = new_state;
            stack[top]->enter();
            top++;
            return true;
        }

        IState* pop() {
            if (top == 0) {
                std::cout << "No State" << std::endl;
            }

            IState* state = stack[top - 1];
            state->exit();
            top--;

            return state;
        }

        bool update() {
            if (top > 0) {
                stack[top - 1]->update();
                return true;
            } else {
                std::cout << "No State" << std::endl;
                return false;
            }
           
        }

    private: 
        //need a stack of states
        IState *stack[MAX_STATES] = {};
        int top;
};
