#include "camera.h"

Camera initCamera(float yaw,float pitch,float speed,
    float sensitivity,glm::vec3 position) {
    Camera camera;

    camera.yaw = yaw;
    camera.pitch = pitch;
    camera.position = position;

    camera.sensitivity = DEFAULT_SENSITIVITY;
    camera.speed = speed;
    
    camera.worldUp = glm::vec3(0.0f,1.0f,0.0f);

    camera.zoom = 70.0f;

    updateCameraVectors(camera);

    return camera;
}

void processCameraMovement(Camera& camera,CameraMovement movement,float delta,bool developer) {
    
    if (movement == IDLE) return;

    glm::vec3& direction = developer ? camera.front : camera.direction;

    // move camera forward
    if (movement == FORWARD) {
        camera.position += camera.speed * direction * delta;
    }

    // move camera backward
    if (movement == BACKWARD) {
        camera.position -= camera.speed * direction * delta;
    }

    // move camera left
    if (movement == LEFT) {
        camera.position -= camera.speed * glm::cross(direction,camera.up) * delta;
    }

    // move camera right
    if (movement == RIGHT) {
        camera.position += camera.speed * glm::cross(direction,camera.up) * delta;
    }

    
}

void processMouseMovement(Camera& camera,double dx,double dy, float delta) {

    dx = dx * camera.sensitivity;
    dy = dy * camera.sensitivity;

    camera.yaw += dx;
    camera.pitch += dy;
    
    if (camera.pitch > 89.0f) {
        camera.pitch = 89.0f;
    }

    if (camera.pitch < -89.0f) {
        camera.pitch = -89.0f;
    }

    updateCameraVectors(camera);
}

// update the camera axis vectors when camera looks around for future movement 
void updateCameraVectors(Camera& camera) {
    glm::vec3 front;
    front.x = cos(glm::radians(camera.yaw)) * cos(glm::radians(camera.pitch));
    front.y = sin(glm::radians(camera.pitch));
    front.z = sin(glm::radians(camera.yaw)) * cos(glm::radians(camera.pitch));

    camera.front = glm::normalize(front);

    glm::vec3 direction;
    direction.x = cos(glm::radians(camera.yaw));
    direction.y = 0;
    direction.z = sin(glm::radians(camera.yaw));
    
    camera.direction = direction;

    glm::vec3 right = glm::normalize(glm::cross(camera.front ,camera.worldUp));
    glm::vec3 up = glm::normalize(glm::cross(right,camera.front ));
    
    camera.up = up; 
    camera.right = right;

}

glm::mat4 getViewMatrix(Camera& camera) {
    return glm::lookAt(camera.position,camera.position+camera.front,camera.up);
}