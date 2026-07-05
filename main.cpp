#include <iostream>
#include <cmath>
#include <limits>

// forward declarations
void gravitySimulation(double height, double time, double gravity);
void displayFall(double distance, double time);
double calculateFall(double time, double gravity);

double heightConfirmation(double height);
bool gravityConfirmation();
double setGravity(double gravity);


int main()
{
    double gravity{9.81}; // earth's gravitation forces as default
    double height{0};
    double time{0};

    bool setGravityOffset = false;

    height = heightConfirmation(height);
    std::cout << "height : " << height << std::endl;
    setGravityOffset = gravityConfirmation();
    if (setGravityOffset)
    {
        gravity = setGravity(gravity);
    }
    std::cout << "gravity : " << gravity << std::endl;

    std::cout << "Calculating data..." << std::endl;
    gravitySimulation(height, time, gravity);

    return 0;
}


double calculateFall(double time, double gravity)
{
    double distance = 0.5 * gravity * std::pow(time, 2.0);
    return distance;
}
void displayFall(double distance, double time)
{
    std::cout << "The object is " << distance << "feet from the ground at " << time << " seconds!" << std::endl;
}

void gravitySimulation(double height, double time, double gravity)
{
    bool simulating = true;

    while (simulating)
    {
        const double deltaTime = 1.0;

        double previousPosition = calculateFall(time, gravity);
        double currentPosition = calculateFall(time + deltaTime, gravity);

        double calculatedPosition = currentPosition - previousPosition;

        height -= calculatedPosition;

        if (height <= 0)
        {
            height = 0; // set height to 0 because it hit the ground
            simulating = false;
        }

        time += deltaTime;

        displayFall(height, time);
    }
}

double heightConfirmation(double height)
{
    bool loopHeight = true;
    std::cout << "You drop a object from a certain height what is that height?" << std::endl;
    while (loopHeight)
    {
        std::cout << "height:";
        std::cin >> height;
        std::cout << "\n";

        if (!std::cin)
        {
            std::cout << "height must be more than 0 and a number!";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max());
        }
        else
            loopHeight = false;
    }
    return height;
}

bool gravityConfirmation()
{
    bool loopGravity = true;
    char changeGravityOption{' '};
    std::cout << "The gravity is 9.81 the gravity on Earth will you change that? type Y or N then enter." << std::endl;

    while (loopGravity)
    {
        std::cin >> changeGravityOption;

        if (changeGravityOption != 'y' && changeGravityOption != 'Y' && changeGravityOption != 'n' && changeGravityOption != 'N')
        {
            std::cout << "Be sure to type either Y or N" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max());
        }
        else
        {
            std::cout << "moving to setting gravity..." << std::endl;
            loopGravity = false;
        }
    }

    if (changeGravityOption == 'y' || changeGravityOption == 'Y')
        return true;
    else
        return false;
}

double setGravity(double gravity)
{
    bool settingGravity = true;

    while (settingGravity)
    {
        double newGravity{};
        std::cout << "Input gravitational forces to be applied in as a number : " << std::endl;
        std::cin >> newGravity;
        if (newGravity >= 0)
        {
            std::cout << "You have selected : " << gravity << std::endl;
            gravity = newGravity;
            settingGravity = false;
        }
        else if (!std::cin)
        {
            std::cout << "Gravity must be a constant number more than or equal to 0" << std::endl;
        }
        else
        {
            std::cout << "Gravity must be a constant number more than or equal to 0" << std::endl;
        }
    }
    return gravity;
}