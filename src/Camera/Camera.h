#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


class Camera
{

    public:
    Camera();
    Camera(const glm::vec3 &eye, const glm::vec3 &center, const glm::vec3 &up);


    // getters
    glm::vec3 eye() const;
    glm::vec3 center() const;
    glm::vec3 up() const;

    // setters
    void eye(const glm::vec3 &eye);
    void center(const glm::vec3 &center);
    void up(const glm::vec3 &up);

    // produce and return view matrix
    glm::mat4 GetViewMatrix() const;

    // camera movements
    void move_forward(float delta);
    void move_backward(float delta);
    void move_left(float delta);
    void move_right(float delta);

private:
    glm::vec3 m_eye;
    glm::vec3 m_center;
    glm::vec3 m_up;

};














#endif // CAMERA_H