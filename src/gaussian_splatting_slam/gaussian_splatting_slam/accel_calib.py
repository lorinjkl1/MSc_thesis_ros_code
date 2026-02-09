import numpy as np
from scipy.optimize import least_squares

def _error(ellipsoid,measurement):
    # ellipsoid is [cx,cy,cz,a,b,c,d,e,f]
    # center = c=[cx,cy,cz]
    # A =  [[a,b,c],
    #       [b,d,e],
    #       [c,e,f]]

    # measurements is  [[x1,y1,z1],
    #                   [x2,y2,z2],
    #                   [x3,y3,z3],
    #                   [x4,y4,z4]]

    c = ellipsoid[0:3]
    A = np.array([[ellipsoid[3],ellipsoid[4],ellipsoid[5]],
                  [ellipsoid[4],ellipsoid[6],ellipsoid[7]],
                  [ellipsoid[5],ellipsoid[7],ellipsoid[8]]])
    error=[]
    for meas in measurement:
        err =np.linalg.norm(A @ meas - c) - 9.81 #difference to 9.81 sphere (scale is in A)
        error.append(err)

    return error




def do_calibration(measurements):
    # measurement is   [[x1,y1,z1],
    #                   [x2,y2,z2],
    #                   [x3,y3,z3],
    #                   [x4,y4,z4],
    #                             .
    #                             .]

    initial_guess = np.array([0, 0, 0, 1, 0, 0, 1, 0, 1],dtype=np.float32)
    #           ellipsoid is [cx,cy,cz,a, b, c, d, e, f]
    # A =  [[a,b,c],
    #       [b,d,e],
    #       [c,e,f]]
    #initial_guess *=9.81


    calib_ellipsoid = least_squares(_error, initial_guess, args=(measurements,))

    calib_center = calib_ellipsoid.x[0:3]

    calib_A = np.array(  [[calib_ellipsoid.x[3],calib_ellipsoid.x[4],calib_ellipsoid.x[5]],
                            [calib_ellipsoid.x[4],calib_ellipsoid.x[6],calib_ellipsoid.x[7]],
                            [calib_ellipsoid.x[5],calib_ellipsoid.x[7],calib_ellipsoid.x[8]]])
    print("calib center : "+str(calib_center))
    print("")
    print("calib Matrix : "+str(calib_A))
    return calib_ellipsoid.x
    




def correct_meas(meas, calib_ellipsoid):

    center = calib_ellipsoid[0:3]

    A = np.array(  [[calib_ellipsoid[3],calib_ellipsoid[4],calib_ellipsoid[5]],
                    [calib_ellipsoid[4],calib_ellipsoid[6],calib_ellipsoid[7]],
                    [calib_ellipsoid[5],calib_ellipsoid[7],calib_ellipsoid[8]]])
    
    return A @ (meas - center)



#ORIGINAL:
#calib center : [-0.05981612  0.01882974 -0.04713617]
#calib Matrix : [[ 1.00044182e+00 -3.23949066e-03 -7.72224679e-04]
# [-3.23949066e-03  1.00018234e+00 -3.68070031e-03]
# [-7.72224679e-04 -3.68070031e-03  1.00054431e+00]]

#calib center : [-0.05983787  0.02040894 -0.06458946]
#calib Matrix : [[ 1.00043508e+00 -2.24411115e-03 -6.69084831e-04]
# [-2.24411115e-03  9.99800929e-01 -3.62678700e-03]
# [-6.69084831e-04 -3.62678700e-03  1.00121558e+00]]



def main(args=None):
    measurements = np.array([
    [0.99, 0.05, 0.01],
    [-1.01, -0.02, 0.03],
    [0.02, 1.02, -0.01],
    [0.01, -0.98, 0.04],
    [0.03, 0.02, 1.01],
    [-0.01, 0.01, -1.00]])
    measurements*=9.81


    calib = do_calibration(measurements=measurements)

    for meas in measurements:
        print(str(correct_meas(meas,calib)))



if __name__ == '__main__':
    main()


