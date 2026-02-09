import numpy as np

def quat_normalise(quat:np.ndarray):
    return quat / np.linalg.norm(quat)


def quat_mult(quat1:np.ndarray,quat2:np.ndarray):
    res = np.zeros_like(quat1)
    res[0] = quat1[0] * quat2[0] - quat1[1] * quat2[1] - quat1[2] * quat2[2] - quat1[3] * quat2[3]
    res[1] = quat1[0] * quat2[1] + quat1[1] * quat2[0] + quat1[2] * quat2[3] - quat1[3] * quat2[2]
    res[2] = quat1[0] * quat2[2] - quat1[1] * quat2[3] + quat1[2] * quat2[0] + quat1[3] * quat2[1]
    res[3] = quat1[0] * quat2[3] + quat1[1] * quat2[2] - quat1[2] * quat2[1] + quat1[3] * quat2[0]
    return res


def rotate_vector_with_quat(vec:np.ndarray,quat:np.ndarray):
    vec_quat=np.zeros_like(quat)
    vec_quat[1:]=vec
    quat_conj=np.zeros_like(quat)
    quat_conj[1:]= -quat[1:]
    quat_conj[0]= quat[0]
    return quat_mult(quat_mult(quat,vec_quat),quat_conj)[1:]


def quat_conjugate(q):
    return np.array([q[0], -q[1], -q[2], -q[3]])

def quat_inv(q):
    return quat_conjugate(q) / np.dot(q,q)


def omega_to_quat(omega, dt):
    """Convert angular velocity to quaternion increment"""
    ang = np.linalg.norm(omega)*dt
    if ang < 1e-9:
        return np.array([1.0, 0.0, 0.0, 0.0])  # no rotation
    axis = omega/np.linalg.norm(omega)
    qw = np.cos(ang/2)
    xyz = axis*np.sin(ang/2)
    return np.array([qw, xyz[0], xyz[1], xyz[2]])



def quat_to_rotmat(q):#
    """Convert unit quaternion q=[qw, qx, qy, qz] to 3×3 rotation matrix (body→world)."""
    qw,qx,qy,qz = q
    return np.array([
        [1-2*(qy*qy+qz*qz), 2*(qx*qy - qz*qw), 2*(qx*qz + qy*qw)],
        [2*(qx*qy + qz*qw), 1-2*(qx*qx+qz*qz), 2*(qy*qz - qx*qw)],
        [2*(qx*qz - qy*qw), 2*(qy*qz + qx*qw), 1-2*(qx*qx+qy*qy)]
    ])



