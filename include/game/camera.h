#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

struct Camera {
    float yaw;
    float pitch;
 
    float speed; // speed camera moves in scene
    float sensitivity;  // affects the turning speed of camera

    glm::vec3 direction; // direction the camera is moving
    glm::vec3 position; // position of camera in scene
    glm::vec3 front;    // where camera is looking at 
    
    glm::vec3 up;       // up direction vector of camera
    glm::vec3 right; // right drection of camera

    glm::vec3 worldUp;  // up direction of scene plane

    float zoom; // fov of camera
};

enum CameraMovement {
    IDLE,
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
};

const float DEFAULT_YAW = -90;
const float DEFAULT_PITCH = 0;

const float DEFAULT_SPEED = 4.317f;
const float DEFAULT_SENSITIVITY = 0.1f;

const float STANDING_OFFSET = 1.62;
const float CROUCHING_OFFSET = 1.54;

Camera initCamera(float yaw = DEFAULT_YAW,float pitch = DEFAULT_PITCH,float speed=DEFAULT_SPEED,
    float sensitivity=DEFAULT_SENSITIVITY,glm::vec3 position=glm::vec3(0.0f,0.0f,0.0f));
void updateCameraVectors(Camera& camera);
void processCameraMovement(Camera& camera,CameraMovement movement,float delta,bool developer=false);
void processMouseMovement(Camera& camera,double dx,double dy, float delta);
glm::mat4 getViewMatrix(Camera& camera);