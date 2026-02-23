#include <windows.h>
#include <GL/glut.h>
#include <vector>
#include <iostream>
#include <algorithm>
#include <stdlib.h>
#include <time.h>
#include <cstdlib> // For random number generation
#include <ctime>   // For seeding random number generator
#include <math.h>
#pragma comment(lib, "winmm.lib")
using namespace std;
# define M_PI           3.14159265358979323846

// Define constants for spaceship health and enemy speed
const int MAX_HEALTH = 100;
const float ENEMY_SPEED = 0.5f;
const int BOSS_HEALTH = 50; // Health of the boss
//class Bullet;

//Defining the boss
bool bossActive = false;
int bossHealth = 25; // Health of the boss



// Global variables for score and health
int score = 0;
int health = 10;

//Defining Enemy
struct Enemy {
    float x, y;
    bool active;
};


struct Boss {
    float x, y;
    int health;
    bool active;
};
Boss boss;


std::vector<Enemy> enemies;
int spaceshipHealth = MAX_HEALTH;

// Initial position of the Boss
GLfloat bossXPosition = 0;
GLfloat bossYPosition = 0;


// Initial position of the spaceship
GLfloat xPosition = 0;
GLfloat yPosition = 0;
GLfloat bulletY = 0.0f;

//Initially the shooting will be off
bool shooting = false;
//pairing the bullets
std::vector<std::pair<GLfloat, GLfloat>> bullets;

// Forward declaration
//bool bulletCollidesWithBoss(const Bullet& bullet, const Boss& boss);

//Text writing function over ridding
void renderBitmapString(float x, float y, float z, void *font, char *string) {
    char *c;
    glRasterPos3f(x, y,z);
    for (c=string; *c != '\0'; c++)
    {
        glutBitmapCharacter(font, *c);
    }
}


//Bullet class
class Bullet {
public:
    GLfloat x;
    GLfloat y;
    Bullet(GLfloat x, GLfloat y) : x(x), y(y) {}
};


// Function to draw and fill the heart
void drawHeart() {
    // Clear the window with current clearing color
    //glClear(GL_COLOR_BUFFER_BIT);
    //glPushMatrix();

    // Set color to red
    glColor3f(1.0, 0.0, 0.0);

    // Begin polygon for filling
    glBegin(GL_POLYGON);

    // Number of points
    int numPoints = 100;
    for(int i = 0; i <= numPoints; i++) {
        // Parameter t, ranging from 0 to 2*PI
        float t = (2 * M_PI / numPoints) * i;

        // Parametric equations of the heart
        float x = 16 * pow(sin(t), 3);
        float y = 13 * cos(t) - 5 * cos(2 * t) - 2 * cos(3 * t) - cos(4 * t);

        // Scale down and adjust to window coordinates
        x *= 0.2; // Adjust scaling to fit in the [-100,100] range
        y *= 0.2; // Adjust scaling to fit in the [-100,100] range

        // Plot the point
        glVertex2f(x, y);
    }

    // End polygon
    glEnd();
    //glPopMatrix();

    // Execute OpenGL functions that are in the queue just to be safe
    //glFlush();
}



//Defining point
struct Point {
    float x, y;
};

//defining Laser
struct Laser {
    Point position;
    float speed;
    bool active;
};

//Initializing Spaceship function and draw bullets function
void spaceShip();
void drawBullets();
void drawBoss();

// Function to draw the score board
// Function to draw the score board using renderBitmapString
void drawScoreBoard() {
    glColor3f(1.0f, 1.0f, 1.0f); // Set color to white
    float x = -95.0f; // x-coordinate of score board
    float y = 90.0f; // y-coordinate of score board
    float z = 0.0f; // z-coordinate of score board
    char scoreStr[50];
    sprintf(scoreStr, "Score: %d", score);
    renderBitmapString(x, y, z, GLUT_BITMAP_HELVETICA_12, scoreStr);
}

// Function to draw the health bar
void drawHealthBar() {
    glColor3f(0.0f, 1.0f, 1.0f); // Set color to red for health bar
    float startX = 30.0f; // Starting x-coordinate of health bar
    float startY = 90.0f; // Starting y-coordinate of health bar
    float spacing = 2.0f; // Spacing between health blocks
    float blockSize = 5.0f; // Size of each health block

    for (int i = 0; i < health; ++i) {

        // Calculate the position of each heart without using glTranslatef
        float heartPosX = startX + i * (spacing + blockSize);
        float heartPosY = startY;

        // Draw the heart at the calculated position
        glPushMatrix();
        glTranslatef(heartPosX, heartPosY, 0);
        drawHeart();
        glPopMatrix();

    }
}

// Function to update health when the spaceship collides with an enemy
void updateHealth() {
    if (health > 0) {
        health--; // Decrease health when collision occurs
    }
}

//Function to randomly spawn enemies
void spawnEnemy() {
    // Randomly spawn an enemy at the top of the screen
    Enemy enemy;
    enemy.x = static_cast<float>(rand() % 200 - 100); // Random x-coordinate within range
    enemy.y = 100.0f; // Spawn at top of the screen
    enemy.active = true;
    enemies.push_back(enemy);
}

//Randomly spawn Boss
void spawnBoss() {
    boss.x = static_cast<float>(rand() % 200 - 100); // Random x-coordinate within range
    boss.y = 90.0f; // Fixed upper coordinate
    boss.health = BOSS_HEALTH;
    boss.active = true;
}

/*
//Checking for bullet's collision with boss
bool bulletCollidesWithBoss(const Bullet& bullet, const Boss& boss) {
    // Calculate the boundaries of the boss's bounding box
    float bossLeft = boss.x - boss.width / 2;   // Left edge of the boss
    float bossRight = boss.x + boss.width / 2;  // Right edge of the boss
    float bossTop = boss.y + boss.height / 2;   // Top edge of the boss
    float bossBottom = boss.y - boss.height / 2;// Bottom edge of the boss

    // Check if the bullet's position is within the boundaries of the boss's bounding box
    if (bullet.x >= bossLeft && bullet.x <= bossRight &&
        bullet.y >= bossBottom && bullet.y <= bossTop) {
        // Collision detected
        return true;
    }

    // No collision detected
    return false;
}
*/



//Update function for enemies
void updateEnemies() {
    for (auto& enemy : enemies) {
        if (enemy.active) {
            // Move enemies down
            enemy.y -= ENEMY_SPEED;

            // Check collision with spaceship
            if (enemy.y < yPosition && enemy.x > xPosition - 10 && enemy.x < xPosition + 10) {
                // Collision with spaceship
                enemy.active = false;
                spaceshipHealth -= 10; // Decrease health
                updateHealth();
                if (spaceshipHealth <= 0) {
                    // Game over
                    std::cout << "Game Over!" << std::endl;
                    //exit(0);
                }
                 // Remove enemy
            }
            /*


            // Check collision with bullets
            for (auto& bullet : bullets) {
                if (enemy.active && bullet.second > enemy.y && bullet.first > enemy.x - 10 && bullet.first < enemy.x + 10) {
                    // Collision with bullet
                    // Increase points or do whatever you need to do
                    // For now, let's just deactivate the enemy and remove the bullet
                    enemy.active = false;
                    bullet.second = 2.0f; // Move bullet out of screen
                }
            }
            */
            // Check collision with bullets
            for (auto& bullet : bullets) {
                 if (enemy.active && bullet.second > enemy.y && bullet.first > enemy.x - 10 && bullet.first < enemy.x + 10) {
                    // Collision with bullet
                    // Increase points or do whatever you need to do
                    score++;
                    // For now, let's just deactivate the enemy and remove the bullet
                    enemy.active = false;
                    bullet.second = 2.0f; // Move bullet out of screen

                    // Remove the bullet from the vector
                    bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
                    [&](const std::pair<GLfloat, GLfloat>& b) {
                    return b.first == bullet.first && b.second == bullet.second;
                    }), bullets.end());

                    // Break out of the loop since the bullet can only hit one enemy
                    break;
                 }
            }

        }
    }

/*
    // Check if the boss is active
    if (bossActive) {
        // Update boss position
        // Check for collisions with bullets and decrement boss health
        for (auto& bullet : bullets) {
            if (bulletCollidesWithBoss(bullet, boss)) {
                bossHealth--; // Decrease boss health
                // Remove bullet or mark it for removal
            }
        }

        // Check if boss health reaches zero
        if (bossHealth <= 0) {
            bossActive = false; // Deactivate boss
            // Switch to game over screen or perform any other necessary actions
        }
    }
    */






    // Remove inactive enemies
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](const Enemy& enemy) {
        return !enemy.active;
    }), enemies.end());
}



void updateBoss() {
    if (boss.active) {
        // Move boss horizontally (you can adjust this logic as needed)
        boss.x += 0.1f; // Move right

        // Check collision with bullets
        for (auto& bullet : bullets) {
            if (boss.active && bullet.second > boss.y - 10 && bullet.first > boss.x - 20 && bullet.first < boss.x + 20) {
                // Collision with bullet
                // Decrease boss health
                boss.health--;
                bullet.second = 2.0f; // Move bullet out of screen

                if (boss.health <= 0) {
                    // Boss defeated, game won
                    std::cout << "You defeated the boss! You win!" << std::endl;
                    exit(0);
                }
            }
        }
    }
}


//Boss boss;
// Declare and initialize the boss variable

//boss.x = 0;
//boss.y = 90;
//boss.width = 20;
//boss.height = 20;

/*
void drawBoss() {

    //Boss boss;
    // Assuming boss is a Boss object
    float bossLeft = boss.x - boss.width / 2;
    float bossRight = boss.x + boss.width / 2;
    float bossTop = boss.y + boss.height / 2;
    float bossBottom = boss.y - boss.height / 2;
    GLfloat bossSize = 20;

    // Set boss color or texture
    glColor3f(1.0f, 0.0f, 0.0f); // Red color for boss (you can change it based on your design)

    // Draw boss shape (for example, a square)
    glPushMatrix();
    glTranslatef(boss.x, boss.y, 0.0f); // Set boss position
    glBegin(GL_QUADS);
    glVertex2f(-bossSize / 2, -bossSize / 2); // Bottom-left
    glVertex2f(bossSize / 2, -bossSize / 2);  // Bottom-right
    glVertex2f(bossSize / 2, bossSize / 2);   // Top-right
    glVertex2f(-bossSize / 2, bossSize / 2);  // Top-left
    glEnd();
    glPopMatrix();
}
*/


void spaceShip()
{


    glPushMatrix();
    glTranslatef(xPosition,yPosition,0.0);

    //white background

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0, -22.0);
    glVertex2f(1.0, -22.0);
    glVertex2f(1.0, -45.0);
    glVertex2f(-1.0, -45.0);

    glEnd();


    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-2.0, -26.0);
    glVertex2f(2.0, -26.0);
    glVertex2f(2.0, -45.0);
    glVertex2f(-2.0, -45.0);

    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-3.0, -30.0);
    glVertex2f(3.0, -30.0);
    glVertex2f(3.0, -45.0);
    glVertex2f(-3.0, -45.0);

    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-4.0, -34.0);
    glVertex2f(4.0, -34.0);
    glVertex2f(4.0, -45.0);
    glVertex2f(-4.0, -45.0);

    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-5.0, -38.0);
    glVertex2f(5.0, -38.0);
    glVertex2f(5.0, -45.0);
    glVertex2f(-5.0, -45.0);

    glEnd();


    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-6.0, -42.0);
    glVertex2f(6.0, -42.0);
    glVertex2f(6.0, -45.0);
    glVertex2f(-6.0, -45.0);

    glEnd();


    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-7.0, -44.0);
    glVertex2f(7.0, -44.0);
    glVertex2f(7.0, -45.0);
    glVertex2f(-7.0, -45.0);

    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-8.0, -46.0);
    glVertex2f(8.0, -46.0);
    glVertex2f(8.0, -45.0);
    glVertex2f(-8.0, -45.0);

    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-9.0, -47.0);
    glVertex2f(-4.0, -47.0);
    glVertex2f(-4.0, -46.0);
    glVertex2f(-9.0, -46.0);

    glEnd();


    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-10.0, -48.0);
    glVertex2f(-6.0, -48.0);
    glVertex2f(-6.0, -47.0);
    glVertex2f(-10.0, -47.0);

    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-11.0, -49.0);
    glVertex2f(-8.0, -49.0);
    glVertex2f(-8.0, -48.0);
    glVertex2f(-11.0, -48.0);

    glEnd();



    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(9.0, -47.0);
    glVertex2f(4.0, -47.0);
    glVertex2f(4.0, -46.0);
    glVertex2f(9.0, -46.0);

    glEnd();


    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(10.0, -48.0);
    glVertex2f(6.0, -48.0);
    glVertex2f(6.0, -47.0);
    glVertex2f(10.0, -47.0);

    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(11.0, -49.0);
    glVertex2f(8.0, -49.0);
    glVertex2f(8.0, -48.0);
    glVertex2f(11.0, -48.0);

    glEnd();

    //side borders, all will be black

    //lower half of the spaceship

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-12.0, -50.0);
    glVertex2f(-8.0, -50.0);
    glVertex2f(-8.0, -49.0);
    glVertex2f(-12.0, -49.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(12.0, -50.0);
    glVertex2f(8.0, -50.0);
    glVertex2f(8.0, -49.0);
    glVertex2f(12.0, -49.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-8.0, -49.0);
    glVertex2f(-6.0, -49.0);
    glVertex2f(-6.0, -48.0);
    glVertex2f(-8.0, -48.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-6.0, -48.0);
    glVertex2f(-4.0, -48.0);
    glVertex2f(-4.0, -47.0);
    glVertex2f(-6.0, -47.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-4.0, -47.0);
    glVertex2f(-2.0, -47.0);
    glVertex2f(-2.0, -46.0);
    glVertex2f(-4.0, -46.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-2.0, -46.0);
    glVertex2f(2.0, -46.0);
    glVertex2f(2.0, -45.0);
    glVertex2f(-2.0, -45.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(8.0, -49.0);
    glVertex2f(6.0, -49.0);
    glVertex2f(6.0, -48.0);
    glVertex2f(8.0, -48.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(6.0, -48.0);
    glVertex2f(4.0, -48.0);
    glVertex2f(4.0, -47.0);
    glVertex2f(6.0, -47.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(4.0, -47.0);
    glVertex2f(2.0, -47.0);
    glVertex2f(2.0, -46.0);
    glVertex2f(4.0, -46.0);

    glEnd();

    //upper half of the body on both side

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-12.0, -49.0);
    glVertex2f(-11.0, -49.0);
    glVertex2f(-11.0, -48.0);
    glVertex2f(-12.0, -48.0);

    glEnd();



    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-11.0, -48.0);
    glVertex2f(-10.0, -48.0);
    glVertex2f(-10.0, -47.0);
    glVertex2f(-11.0, -47.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-10.0, -47.0);
    glVertex2f(-9.0, -47.0);
    glVertex2f(-9.0, -46.0);
    glVertex2f(-10.0, -46.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-9.0, -46.0);
    glVertex2f(-8.0, -46.0);
    glVertex2f(-8.0, -45.0);
    glVertex2f(-9.0, -45.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-8.0, -45.0);
    glVertex2f(-7.0, -45.0);
    glVertex2f(-7.0, -44.0);
    glVertex2f(-8.0, -44.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(12.0, -49.0);
    glVertex2f(11.0, -49.0);
    glVertex2f(11.0, -48.0);
    glVertex2f(12.0, -48.0);
    glEnd();



    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(11.0, -48.0);
    glVertex2f(10.0, -48.0);
    glVertex2f(10.0, -47.0);
    glVertex2f(11.0, -47.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(10.0, -47.0);
    glVertex2f(9.0, -47.0);
    glVertex2f(9.0, -46.0);
    glVertex2f(10.0, -46.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(9.0, -46.0);
    glVertex2f(8.0, -46.0);
    glVertex2f(8.0, -45.0);
    glVertex2f(9.0, -45.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(8.0, -45.0);
    glVertex2f(7.0, -45.0);
    glVertex2f(7.0, -44.0);
    glVertex2f(8.0, -44.0);

    glEnd();


    //upper half of the body

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-7.0, -44.0);
    glVertex2f(-6.0, -44.0);
    glVertex2f(-6.0, -42.0);
    glVertex2f(-7.0, -42.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-6.0, -42.0);
    glVertex2f(-5.0, -42.0);
    glVertex2f(-5.0, -38.0);
    glVertex2f(-6.0, -38.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-5.0, -38.0);
    glVertex2f(-4.0, -38.0);
    glVertex2f(-4.0, -34.0);
    glVertex2f(-5.0, -34.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-4.0, -34.0);
    glVertex2f(-3.0, -34.0);
    glVertex2f(-3.0, -30.0);
    glVertex2f(-4.0, -30.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-3.0, -30.0);
    glVertex2f(-2.0, -30.0);
    glVertex2f(-2.0, -26.0);
    glVertex2f(-3.0, -26.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-2.0, -26.0);
    glVertex2f(-1.0, -26.0);
    glVertex2f(-1.0, -22.0);
    glVertex2f(-2.0, -22.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0, -22.0);
    glVertex2f(1.0, -22.0);
    glVertex2f(1.0, -18.0);
    glVertex2f(-1.0, -18.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(7.0, -44.0);
    glVertex2f(6.0, -44.0);
    glVertex2f(6.0, -42.0);
    glVertex2f(7.0, -42.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(6.0, -42.0);
    glVertex2f(5.0, -42.0);
    glVertex2f(5.0, -38.0);
    glVertex2f(6.0, -38.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(5.0, -38.0);
    glVertex2f(4.0, -38.0);
    glVertex2f(4.0, -34.0);
    glVertex2f(5.0, -34.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(4.0, -34.0);
    glVertex2f(3.0, -34.0);
    glVertex2f(3.0, -30.0);
    glVertex2f(4.0, -30.0);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(3.0, -30.0);
    glVertex2f(2.0, -30.0);
    glVertex2f(2.0, -26.0);
    glVertex2f(3.0, -26.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(2.0, -26.0);
    glVertex2f(1.0, -26.0);
    glVertex2f(1.0, -22.0);
    glVertex2f(2.0, -22.0);

    glEnd();




    //blue core

    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0, -34.0);
    glVertex2f(1.0, -34.0);
    glVertex2f(1.0, -32.0);
    glVertex2f(-1.0, -32.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-2.0, -38.0);
    glVertex2f(2.0, -38.0);
    glVertex2f(2.0, -34.0);
    glVertex2f(-2.0, -34.0);

    glEnd();


    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-3.0, -38.0);
    glVertex2f(3.0, -38.0);
    glVertex2f(3.0, -43.0);
    glVertex2f(-3.0, -43.0);

    glEnd();


    // red texture, lower half


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-8.0, -48.0);
    glVertex2f(-7.0, -48.0);
    glVertex2f(-7.0, -47.0);
    glVertex2f(-8.0, -47.0);

    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-7.0, -47.0);
    glVertex2f(-5.0, -47.0);
    glVertex2f(-5.0, -46.0);
    glVertex2f(-7.0, -46.0);

    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-6.0, -46.0);
    glVertex2f(-4.0, -46.0);
    glVertex2f(-4.0, -45.0);
    glVertex2f(-6.0, -45.0);

    glEnd();



    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(8.0, -48.0);
    glVertex2f(7.0, -48.0);
    glVertex2f(7.0, -47.0);
    glVertex2f(8.0, -47.0);

    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(7.0, -47.0);
    glVertex2f(5.0, -47.0);
    glVertex2f(5.0, -46.0);
    glVertex2f(7.0, -46.0);

    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(6.0, -46.0);
    glVertex2f(4.0, -46.0);
    glVertex2f(4.0, -45.0);
    glVertex2f(6.0, -45.0);

    glEnd();



    //red texture upper half

    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-3.0, -44.0);
    glVertex2f(3.0, -44.0);
    glVertex2f(3.0, -43.0);
    glVertex2f(-3.0, -43.0);

    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0, -30.0);
    glVertex2f(1.0, -30.0);
    glVertex2f(1.0, -27.0);
    glVertex2f(-1.0, -27.0);

    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0, -32.0);
    glVertex2f(1.0, -32.0);
    glVertex2f(1.0, -31.0);
    glVertex2f(-1.0, -31.0);

    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-4.0, -43.0);
    glVertex2f(-3.0, -43.0);
    glVertex2f(-3.0, -38.0);
    glVertex2f(-4.0, -38.0);

    glEnd();



    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-3.0, -38.0);
    glVertex2f(-2.0, -38.0);
    glVertex2f(-2.0, -34.0);
    glVertex2f(-3.0, -34.0);

    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-2.0, -34.0);
    glVertex2f(-1.0, -34.0);
    glVertex2f(-1.0, -32.0);
    glVertex2f(-2.0, -32.0);

    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(4.0, -43.0);
    glVertex2f(3.0, -43.0);
    glVertex2f(3.0, -38.0);
    glVertex2f(4.0, -38.0);

    glEnd();



    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(3.0, -38.0);
    glVertex2f(2.0, -38.0);
    glVertex2f(2.0, -34.0);
    glVertex2f(3.0, -34.0);

    glEnd();


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(2.0, -34.0);
    glVertex2f(1.0, -34.0);
    glVertex2f(1.0, -32.0);
    glVertex2f(2.0, -32.0);

    glEnd();
    glPopMatrix();


}

void drawBullets() {
    glColor3f(0.0f, 0.0f, 1.0f); // Blue color for bullets
    for (const auto& bullet : bullets) {
        glPushMatrix(); // Save current matrix
        glTranslatef(bullet.first, bullet.second, 0.0f);


        //glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_QUADS);
        glVertex2f(-0.5, -24.0);
        glVertex2f(0.5, -24.0);
        glVertex2f(0.5, -22.0);
        glVertex2f(-0.5, -22.0);

        glEnd();

        glPopMatrix(); // Restore previous matrix
    }
}

void information()
{
    //gluOrtho2D(-1,1,-1,1);
    //glClearColor(0.1294f, 0.1294f, 0.1294f, 1.0f); // Set background color to dark grey
    glClearColor(0.0, 0.0, 0.0, 1.0f); // Set background color to dark grey
    glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer (background)
    glLoadIdentity();

    glColor3f(1.0f, 0.0f, 0.0f); // Set text color to orange


    // Render the title with a different font (GLUT_BITMAP_HELVETICA_18)
    renderBitmapString(-40, 90, 0.0, GLUT_BITMAP_HELVETICA_18, "SPACE SENTINELS - ASTEROID ANNIHILATION CHRONICLES");


    // Render the subtitle with a different font (GLUT_BITMAP_8_BY_13)
    renderBitmapString(-15, 80, 0.0, GLUT_BITMAP_8_BY_13, "Computer Graphics (Section G)");

    // Render the group members with a different font (GLUT_BITMAP_TIMES_ROMAN_24)
    renderBitmapString(-90, 70, 0.0, GLUT_BITMAP_TIMES_ROMAN_24, "Group Members:");

    glColor3f(1.0f, 1.0f, 1.0f); // Set text color to white

    glBegin(GL_LINES);
    glVertex2f(-100, 65);
    glVertex2f(100, 65);
    glEnd();

    renderBitmapString(-85, 60, 0.0f, GLUT_BITMAP_HELVETICA_12, "ID");
    renderBitmapString(-20, 60, 0.0f, GLUT_BITMAP_HELVETICA_12, "Name");
    renderBitmapString(45, 60, 0.0f, GLUT_BITMAP_HELVETICA_12, "Contribution");

    renderBitmapString(-90, 50, 0.0f, GLUT_BITMAP_HELVETICA_12, "22-48697-3");
    renderBitmapString(-30, 50, 0.0f, GLUT_BITMAP_HELVETICA_12, "ASHIQUR RAHMAN SARON");
    renderBitmapString(50, 50, 0.0f, GLUT_BITMAP_HELVETICA_12, "20");

    renderBitmapString(-90, 40, 0.0f, GLUT_BITMAP_HELVETICA_12, "22-48679-3");
    renderBitmapString(-30, 40, 0.0f, GLUT_BITMAP_HELVETICA_12, "HASIN ALMAS SIFAT");
    renderBitmapString(50, 40, 0.0f, GLUT_BITMAP_HELVETICA_12, "20");

    renderBitmapString(-90, 30, 0.0f, GLUT_BITMAP_HELVETICA_12, "22-46495-1");
    renderBitmapString(-30, 30, 0.0f, GLUT_BITMAP_HELVETICA_12, "MAHMUDA AKTER MUNNI");
    renderBitmapString(50, 30, 0.0f, GLUT_BITMAP_HELVETICA_12, "20");

    renderBitmapString(-90, 20, 0.0f, GLUT_BITMAP_HELVETICA_12, "21-45289-2");
    renderBitmapString(-30, 20, 0.0f, GLUT_BITMAP_HELVETICA_12, "NABILA TABASSUM BORSHA");
    renderBitmapString(50, 20, 0.0f, GLUT_BITMAP_HELVETICA_12, "20");

    renderBitmapString(-90, 10, 0.0f, GLUT_BITMAP_HELVETICA_12, "21-44853-2 ");
    renderBitmapString(-30, 10, 0.0f, GLUT_BITMAP_HELVETICA_12, "AMIT HASAN RUHIN");
    renderBitmapString(50, 10, 0.0f, GLUT_BITMAP_HELVETICA_12, "20");

    glBegin(GL_LINES);
    glVertex2f(-100, 5);
    glVertex2f(100, 5);
    glEnd();

    glColor3f(0.0f, 1.0f, 0.0f); // Set text color to green

    // Render the supervisor information with a different font (GLUT_BITMAP_9_BY_15)
    renderBitmapString(-7.0, -5, 0.0f, GLUT_BITMAP_9_BY_15, "Supervised by:");
    renderBitmapString(-15, -15, 0.0f, GLUT_BITMAP_9_BY_15, "Mahfujur Rahman (Lecturer)");
    renderBitmapString(-18.0, -25, 0.0f, GLUT_BITMAP_9_BY_15, "Department of Computer Science");
    renderBitmapString(-20.3, -35, 0.0f, GLUT_BITMAP_9_BY_15, "Faculty of Science and Technology");
    renderBitmapString(-32.0, -45, 0.0f, GLUT_BITMAP_9_BY_15, "American International University-Bangladesh (AIUB)");
    glColor3f(1.0f, 0.5f, 0.0f);
    renderBitmapString(-15.0, -80, 0.0f, GLUT_BITMAP_9_BY_15, "Press ESCAPE key to Enter Game");

    glFlush();
    glutSwapBuffers();
}

void display() {
    glClearColor(0.85f, 0.85f, 0.9f, 1.0f);
    glClearColor(0.1294f, 0.1294f, 0.1294f, 1.0f);
 // Set background color to black and opaque
    glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer (background)
    glLoadIdentity();



    /*
    for (int i = 0; i < numStarsDrawn; ++i) {
        drawStars1(stars[i].x, stars[i].y, stars[i].size, stars[i].r, stars[i].g, stars[i].b);
    }

    //drawStars(1000); // Draw 100 stars
    //drawStar();
    drawStarrySky(1000,0.5,2.5,-100,100,-100,100);
    */
    spaceShip();
    drawBullets();
    /*

    if (bossActive) {
        drawBoss(); // Draw the boss
    } else {
        // Draw the game over screen
        cout<<"Game over"<<endl;
    }
    */


    // Draw enemies
    glColor3f(1.0f, 0.0f, 0.0f); // Red color for enemies
    for (const auto& enemy : enemies) {
        if (enemy.active) {
            glPushMatrix(); // Save current matrix
            glTranslatef(enemy.x, enemy.y, 0.0f);

            // Draw enemy box
            glBegin(GL_QUADS);
            glVertex2f(-10.0f, -10.0f); // Bottom-left
            glVertex2f(10.0f, -10.0f);  // Bottom-right
            glVertex2f(10.0f, 10.0f);   // Top-right
            glVertex2f(-10.0f, 10.0f);  // Top-left
            glEnd();

            glPopMatrix(); // Restore previous matrix
        }
    }

    // Draw the score board
    drawScoreBoard();

    // Draw the health bar
    drawHealthBar();

    // Swap buffers to display the rendered frame
    //glutSwapBuffers();


    // Draw boss
    if (boss.active) {
        glColor3f(0.0f, 1.0f, 0.0f); // Green color for boss
        glPushMatrix(); // Save current matrix
        glTranslatef(boss.x, boss.y, 0.0f);

        // Draw boss box
        glBegin(GL_QUADS);
        glVertex2f(-20.0f, -10.0f); // Bottom-left
        glVertex2f(20.0f, -10.0f);  // Bottom-right
        glVertex2f(20.0f, 10.0f);   // Top-right
        glVertex2f(-20.0f, 10.0f);  // Top-left
        glEnd();

        glPopMatrix(); // Restore previous matrix
    }



    glFlush(); // Render now
    glutSwapBuffers();

}


void moveSpaceship()
{
    if(xPosition < 900 ){
        xPosition += 0.9f;
    }
}





void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:
            if(yPosition<110)
              yPosition += 0.9f; // Move up
            break;
        case GLUT_KEY_DOWN:
            if(yPosition>-50)
              yPosition -= 0.9f; // Move down
            break;
        case GLUT_KEY_LEFT:
            if(xPosition>-90)
              xPosition -= 0.9f; // Move left
            //moveSpaceship();
            break;
        case GLUT_KEY_RIGHT:
            //xPosition += 0.9f; // Move right
            if(xPosition<100){
                xPosition += 0.9f;
            }
            //moveSpaceship();
            break;
    }

    glutPostRedisplay(); // Redraw the scene
}



void keyboard(unsigned char key, int x, int y) {
    switch (key) {


        case 27:
            //switchScreens(10);
            glutDisplayFunc(display);
            //switchToRainScreen();
            //glutDisplayFunc(backGround);

            glutPostRedisplay();
            break;


        case 13: // ASCII code for Enter key
            // Start shooting when Enter key is pressed
            shooting = true;
            // Calculate the position of the tip of the spaceship
            GLfloat tipX = xPosition;
            GLfloat tipY = yPosition + 5.0f; // Assuming the spaceship height is 32.0f
            bullets.push_back(std::make_pair(tipX, tipY)); // Create bullet at the tip position
            break;
    }
}



void update(int value) {
    if (shooting) {
        // Move bullets upward
        for (auto& bullet : bullets) {
            bullet.second += 0.9f; // Adjust the value as needed
        }
    }

    // Check if the player reaches 100 points and the boss is not active
    if (score >= 100 && !bossActive) {
        spawnBoss(); // Function to initialize boss
        bossActive = true;
    }

    /*
    // Move stars down by decrementing starYPos
    starYPos -= 1.0f;


    // Draw next group of stars if needed
    if (numStarsDrawn < numStarsPerGroup * numGroups) {
        generateStars();
    } else {
        // Reset for next group of stars
        starYPos = 100.0f;
        numStarsDrawn = 0;
        currentGroup = (currentGroup + 1) % numGroups;
    }
    */

    // Spawn enemies periodically
    if (rand() % 100 == 0) {
        spawnEnemy();
    }

    // Update enemies
    updateEnemies();


    // Check if the score reaches 100 to spawn the boss
    if (score >= 5
         && !boss.active) {
        spawnBoss();
    }

    // Update boss position and handle collisions
    updateBoss();


    glutPostRedisplay(); // Redraw the scene
    glutTimerFunc(16, update, 0); // Call update function again after 16 milliseconds
}



void reshape(int w,int h)
{
    glViewport(0,0,(GLsizei)w,(GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    //gluOrtho2D(-50,50,-50,50);
    gluOrtho2D(-100,100,-100,100);
    glMatrixMode(GL_MODELVIEW);
}


void init() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // Set background color to white
}



int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(640, 480); // Set the window's initial width & height
    glutInitWindowPosition(80, 50);  // Set the window's initial position according to the monitor
    glutCreateWindow("Spaceship Game"); // Create a window with the given title
    // Initialize boss object inside main function
    //boss.x = 0;
    //boss.y = 90;
    //boss.width = 20;
    //boss.height = 20;
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glutDisplayFunc(information); // Register display callback handler for window re-paint
    //switchToRainScreen();

    //glutReshapeFunc();
    //glutReshapeFunc(reshape);
    /*
    if(introPage){
        glutTimerFunc(0, updateRain, 0); // Start update loop
    }
    */
    //glutTimerFunc(0, updateRain, 0);



    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys); // Register special key event handler
    glutKeyboardFunc(keyboard); // Register keyboard event handler
    init();
    glutTimerFunc(0, update, 0);

    glutMainLoop(); // Enter the event-processing loop

    return 0;
}





