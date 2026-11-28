#include "Vector3.h"

#include "Matrix.h"

void Vector3::MultiplyOnMatrix(const Matrix& m) {
    const float ny = (float)((double)m.up.y * z + (double)m.right.y * x + (double)m.front.y * y);
    const float nz = (float)((double)m.up.z * z + (double)m.right.z * x + (double)m.front.z * y);
    const float nx = (float)((double)m.up.x * z + (double)m.front.x * y + (double)x * m.right.x);
    x              = nx;
    y              = ny;
    z              = nz;
}
