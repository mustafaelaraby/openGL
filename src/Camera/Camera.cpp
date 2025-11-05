#include "Camera.h"

Camera::Camera()
{
    m_eye = glm::vec3(0.0f, 0.0f, 0.0f);  
    m_center = glm::vec3(0.0f, 0.0f, -1.0f);
    m_up = glm::vec3(0.0f, 1.0f, 0.0f);
}

Camera::Camera(const glm::vec3 &eye, const glm::vec3 &center, const glm::vec3 &up)
    : m_eye(eye), m_center(center), m_up(up)
{
}

glm::vec3 Camera::eye() const
{
    return m_eye;
}

glm::vec3 Camera::center() const
{
    return m_center;
}

glm::vec3 Camera::up() const
{
    return m_up;
}

void Camera::eye(const glm::vec3 &eye)
{
    m_eye = eye;
}

void Camera::center(const glm::vec3 &center)
{
    m_center = center;
}

void Camera::up(const glm::vec3 &up)
{
    m_up = up;
}

glm::mat4 Camera::GetViewMatrix() const
{
    return glm::lookAt(m_eye, m_center, m_up);
}

void Camera::move_forward(float delta)
{
    m_eye.z -=  delta;
}

void Camera::move_backward(float delta)
{
    m_eye.z +=  delta;
}

void Camera::move_left(float delta)
{

}

void Camera::move_right(float delta)
{
}
