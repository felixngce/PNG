
// Constructor implementation
template<typename T>
Vector3DType<T>::Vector3DType(T x, T y, T z) : x(x), y(y), z(z) {}

// Addition operator implementation
template<typename T>
Vector3DType<T> Vector3DType<T>::operator+(const Vector3DType& v) const {
    return Vector3DType(x + v.x, y + v.y, z + v.z);
}

// Subtraction operator implementation
template<typename T>
Vector3DType<T> Vector3DType<T>::operator-(const Vector3DType& v) const {
    return Vector3DType(x - v.x, y - v.y, z - v.z);
}

// Scalar multiplication operator implementation
template<typename T>
Vector3DType<T> Vector3DType<T>::operator*(T scalar) const {
    return Vector3DType(x * scalar, y * scalar, z * scalar);
}

// Scalar division operator implementation
template<typename T>
Vector3DType<T> Vector3DType<T>::operator/(T scalar) const {
    if (scalar == T(0)) {
        throw std::invalid_argument("Math Error, division by zero.");
    }
    return Vector3DType(x / scalar, y / scalar, z / scalar);
}


////////////////// CALCULATIONS //////////////////
// Magnitude (length of the vector)
template<typename T>
T Vector3DType<T>::magnitude() const {
    return static_cast<T>(sqrt(x * x + y * y + z * z));
}

// Normalize the vector (Standard Unit Vector)
template<typename T>
Vector3DType<T> Vector3DType<T>::normalize() const {
    T mag = magnitude();
    if (mag == T(0)) {
        throw std::invalid_argument("Cannot normalize a zero-length vector.");
    }
    return Vector3DType(x / mag, y / mag, z / mag);
}



/////////////////////////////////////////////////////////////////////
// Computing the normal of the vector (only meaningful in 3D)
template<typename T>
Vector3DType<T> Vector3DType<T>::normalVector_Line() const {
    return normalize(); // Normal vector is the normalized vector itself
}
////////////////////////////////////////////////////////////////////



// Computing the normal of a Plane using 3 points (2 direction vectors)
template<typename T>
Vector3DType<T> Vector3DType<T>::normalVector_Plane(const Vector3DType& point1, const Vector3DType& point2, const Vector3DType& point3) {
    Vector3DType<T> v1 = point2 - point1; // Vector from point1 to point2
    Vector3DType<T> v2 = point3 - point1; // Vector from point1 to point3
    return crossProduct(v1, v2); // Cross product gives the normal
}

// Form the vector from two points
template<typename T>
Vector3DType<T> Vector3DType<T>::formVector(const Vector3DType& point1, const Vector3DType& point2) {
    return point2 - point1; // Direction vector from point1 to point2
}

// Midpoint between two points
template<typename T>
Vector3DType<T> Vector3DType<T>::midPoint(const Vector3DType& point1, const Vector3DType& point2) {
    return Vector3DType((point1.x + point2.x) / T(2), (point1.y + point2.y) / T(2), (point1.z + point2.z) / T(2));
}

// Dot Product
template<typename T>
T Vector3DType<T>::dotProduct(const Vector3DType& point1, const Vector3DType& point2) {
    return (point1.x * point2.x) + (point1.y * point2.y) + (point1.z * point2.z);
}

// Cross product
template<typename T>
Vector3DType<T> Vector3DType<T>::crossProduct(const Vector3DType& point1, const Vector3DType& point2) {
    return Vector3DType(
        point1.y * point2.z - point1.z * point2.y,
        point1.z * point2.x - point1.x * point2.z,
        point1.x * point2.y - point1.y * point2.x
    );
}

// Check if lines are parallel
template<typename T>
bool Vector3DType<T>::areParallel_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
                                             const Vector3DType& line2Start, const Vector3DType& line2End) {
    Vector3DType direction1 = line1End - line1Start;
    Vector3DType direction2 = line2End - line2Start;
    return crossProduct(direction1, direction2).magnitude() == T(0); // Check if the cross product is zero
}

// Check if a line is parallel to a plane
//if parallel, direction vector of line should be perpendicular to normal of plane
template<typename T>
bool Vector3DType<T>::areParallel_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
                                              const Vector3DType& planeNormal) {
    Vector3DType lineDirection = lineEnd - lineStart;
    return dotProduct(lineDirection, planeNormal) == T(0); // Dot product should be zero
}

// Check if two planes are parallel
//if parallel, cross product should be 0
template<typename T>
bool Vector3DType<T>::areParallel_PlaneToPlane(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2) {
    return crossProduct(planeNormal1, planeNormal2).magnitude() == T(0); // Check if the cross product is zero
}

// Check if lines are perpendicular
// if two lines are perpendicular dot product = 0
template<typename T>
bool Vector3DType<T>::arePerpendicular_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
                                                  const Vector3DType& line2Start, const Vector3DType& line2End) {
    Vector3DType direction1 = line1End - line1Start;
    Vector3DType direction2 = line2End - line2Start;
    return dotProduct(direction1, direction2) == T(0); // Dot product should be zero
}


// Check if a line is perpendicular to a plane
template<typename T>
bool Vector3DType<T>::arePerpendicular_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
                                                   const Vector3DType& planeNormal) {
    Vector3DType lineDirection = lineEnd - lineStart;

    // First check if the line is not parallel to the plane
    if (dotProduct(lineDirection, planeNormal) == T(0)) {
        return false; // Not perpendicular, as it's parallel
    }

    // Check if lineDirection is a scalar multiple of planeNormal
    Vector3DType normalizedLineDir = lineDirection.normalize();
    Vector3DType normalizedPlaneNormal = planeNormal.normalize();

    return (normalizedLineDir == normalizedPlaneNormal) || (normalizedLineDir == -normalizedPlaneNormal);
}

// Check if two planes are perpendicular
template<typename T>
bool Vector3DType<T>::arePerpendicular_PlaneToPlane(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2) {
    return dotProduct(planeNormal1, planeNormal2) == T(0); // Dot product should be zero
}

////////////////// ANGLE //////////////////

template<typename T>
T Vector3DType<T>::angle_3D(const Vector3DType& line1Start, const Vector3DType& line1End, 
                            const Vector3DType& line2Start, const Vector3DType& line2End) {
    Vector3DType direction1 = line1End - line1Start;
    Vector3DType direction2 = line2End - line2Start;

    T dotProd = dotProduct(direction1, direction2);
    T magnitudes = direction1.magnitude() * direction2.magnitude();

    if (magnitudes == T(0)) {
        throw std::runtime_error("Magnitude of one or both vectors is zero.");
    }

    return std::acos(dotProd / magnitudes); // Return the angle in radians
}

template<typename T>
T Vector3DType<T>::angle_BetweenLines(const Vector3DType& line1Start, const Vector3DType& line1End, 
                                      const Vector3DType& line2Start, const Vector3DType& line2End){
    return angle_3D(line1Start, line1End, line2Start, line2End);
}

template<typename T>
T Vector3DType<T>::angle_BetweenLinePlane(const Vector3DType& lineStart, const Vector3DType& lineEnd, 
                                          const Vector3DType& planeNormal) const {
    Vector3DType lineDirection = lineEnd - lineStart;
    T dotProd = dotProduct(lineDirection, planeNormal);
    T magnitudes = lineDirection.magnitude() * planeNormal.magnitude();

    if (magnitudes == T(0)) {
        throw std::runtime_error("Magnitude of the line direction or plane normal is zero.");
    }

    // Angle between the line direction and the plane normal
    T cosTheta = dotProd / magnitudes;

    // Angle between the line and the plane is the complement of the angle between line direction and plane normal
    return T(M_PI_2) - std::acos(cosTheta); // M_PI_2 is pi/2 (90 degrees)
}

template<typename T>
T Vector3DType<T>::angle_BetweenPlanes(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2) const {
    T dotProd = dotProduct(planeNormal1, planeNormal2);
    T magnitudes = planeNormal1.magnitude() * planeNormal2.magnitude();

    if (magnitudes == T(0)) {
        throw std::runtime_error("Magnitude of one or both plane normals is zero.");
    }

    return std::acos(dotProd / magnitudes); // Angle between two planes
}

template<typename T>
T Vector3DType<T>::angle_RadtoDeg(const T angleRad) const {
    return angleRad * (T(180) / M_PI); // M_PI is the constant for pi from math.h
}

template<typename T>
T Vector3DType<T>::angle_DegtoRad(const T angleDeg) const {
    return angleDeg * (M_PI / T(180));
}

////////////////// DISTANCE //////////////////
template<typename T>
T Vector3DType<T>::distance_PointToPoint(const Vector3DType& point1, const Vector3DType& point2){
    return (point2 - point1).magnitude();  // Use magnitude of the difference vector
}

template<typename T>
T Vector3DType<T>::distance_PointToLine(const Vector3DType& point, const Vector3DType& lineStart, const Vector3DType& lineEnd) const {
    Vector3DType lineDirection = lineEnd - lineStart;
    Vector3DType pointToStart = point - lineStart;
    Vector3DType crossProd = crossProduct(pointToStart, lineDirection);
    return crossProd.magnitude() / lineDirection.magnitude();  // Distance is the magnitude of the cross product over line magnitude
}

template<typename T>
T Vector3DType<T>::distance_PointToPlane(const Vector3DType& point, const Vector3DType& planePoint, const Vector3DType& planeNormal) const {
    Vector3DType pointToPlane = point - planePoint;
    return std::abs(dotProduct(pointToPlane, planeNormal)) / planeNormal.magnitude();  // Project the point onto the normal
}

template<typename T>
T Vector3DType<T>::distance_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End, 
                                       const Vector3DType& line2Start, const Vector3DType& line2End) const {
    Vector3DType direction1 = line1End - line1Start;
    Vector3DType direction2 = line2End - line2Start;
    Vector3DType diff = line2Start - line1Start;

    Vector3DType crossDir = crossProduct(direction1, direction2);
    T denominator = crossDir.magnitude();

    if (denominator == T(0)) {
        return T(0);  // Lines are parallel, or intersect
    }

    return std::abs(dotProduct(diff, crossDir)) / denominator;  // Distance between skew lines
}

template<typename T>
T Vector3DType<T>::distance_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd, 
                                        const Vector3DType& planePoint, const Vector3DType& planeNormal) const {
    Vector3DType lineDirection = lineEnd - lineStart;
    T dotProd = dotProduct(lineDirection, planeNormal);
    
    if (dotProd == T(0)) {
        throw std::runtime_error("The line is parallel to the plane.");
    }

    Vector3DType pointToPlane = planePoint - lineStart;
    return std::abs(dotProduct(pointToPlane, planeNormal)) / planeNormal.magnitude();  // Distance between the line and the plane
}

template<typename T>
T Vector3DType<T>::distance_PlaneToPlane(const Vector3DType& planePoint1, const Vector3DType& planeNormal1, 
                                         const Vector3DType& planePoint2, const Vector3DType& planeNormal2) const {
    // Check if the planes are parallel (their normal vectors must be parallel)
    if (crossProduct(planeNormal1, planeNormal2).magnitude() != T(0)) {
        throw std::runtime_error("Planes are not parallel.");
    }

    Vector3DType pointDiff = planePoint2 - planePoint1;
    return std::abs(dotProduct(pointDiff, planeNormal1)) / planeNormal1.magnitude();  // Distance between two parallel planes
}

////////////////// ORTHOGONAL PROJECTIONS //////////////////
//Orthogonal Projection of a Point onto a Line
//Projects a given point onto a specified line using vector projection.
template<typename T>
Vector3DType<T> Vector3DType<T>::orthogonalProjection_PointToLine(const Vector3DType& point, 
                                                                  const Vector3DType& lineStart, 
                                                                  const Vector3DType& lineEnd){
    Vector3DType lineDirection = formVector(lineStart, lineEnd); // Direction vector of the line
    Vector3DType pointToStart = formVector(lineStart, point); // Vector from line start to point
    T t = dotProduct(pointToStart, lineDirection) / dotProduct(lineDirection, lineDirection); // Projection factor

    return lineStart + (lineDirection * t); // Projected point on the line
}

//Orthogonal Projection of a Point onto a Plane
//Projects a point onto a plane defined by a normal and a point on the plane
template<typename T>
Vector3DType<T> Vector3DType<T>::orthogonalProjection_PointToPlane(const Vector3DType& point, 
                                                                  const Vector3DType& planeNormal, 
                                                                  const Vector3DType& planePoint) const {
    Vector3DType pointToPlane = formVector(planePoint, point); // Vector from plane point to the point
    T distance = dotProduct(pointToPlane, planeNormal) / planeNormal.magnitude(); // Distance from point to plane

    return point - (planeNormal * distance); // Projected point on the plane
}

//Orthogonal Projection of One Line onto Another Line
//Projects one line onto another line
template<typename T>
Vector3DType<T> Vector3DType<T>::orthogonalProjection_LineToLine(const Vector3DType& line1Start, 
                                                                const Vector3DType& line1End, 
                                                                const Vector3DType& line2Start, 
                                                                const Vector3DType& line2End) const {
    Vector3DType direction1 = formVector(line1Start, line1End);
    Vector3DType direction2 = formVector(line2Start, line2End);
    
    Vector3DType line1ToLine2 = formVector(line1Start, line2Start);
    
    T t = dotProduct(line1ToLine2, direction2) / dotProduct(direction1, direction2); // Projection factor

    return line1Start + (direction1 * t); // Projected line point on the second line
}

//Orthogonal Projection of a Line onto a Plane
//Projects a line onto a plane, giving the projected point of the line on the plane
template<typename T>
Vector3DType<T> Vector3DType<T>::orthogonalProjection_LineToPlane(const Vector3DType& lineStart, 
                                                                 const Vector3DType& lineEnd, 
                                                                 const Vector3DType& planeNormal, 
                                                                 const Vector3DType& planePoint) const {
    Vector3DType lineDirection = formVector(lineStart, lineEnd);
    T distance = dotProduct(formVector(planePoint, lineStart), planeNormal) / planeNormal.magnitude(); // Distance from line to plane

    return lineStart - (planeNormal * distance); // Projected line start on the plane
}

//Orthogonal Projection of One Plane onto Another Plane
//Projects one plane onto another. It checks for parallelism first to avoid undefined behavior
template<typename T>
Vector3DType<T> Vector3DType<T>::orthogonalProjection_PlaneToPlane(const Vector3DType& planeNormal1, 
                                                                  const Vector3DType& planePoint1, 
                                                                  const Vector3DType& planeNormal2, 
                                                                  const Vector3DType& planePoint2) const {
    // Assuming both planes are not parallel
    if (crossProduct(planeNormal1, planeNormal2).magnitude() == T(0)) {
        throw std::runtime_error("Planes are parallel, projection is undefined.");
    }

    // Find a point on the second plane that is the projection of a point on the first plane
    Vector3DType pointOnPlane1 = planePoint1; // Any point on the first plane
    Vector3DType pointToSecondPlane = formVector(planePoint2, pointOnPlane1);

    T distance = dotProduct(pointToSecondPlane, planeNormal2) / planeNormal2.magnitude(); // Distance from the point to the second plane
    return pointOnPlane1 - (planeNormal2 * distance); // Projected point on the second plane
}

////////////////// REFLECTIONS //////////////////
//Orthogonal Reflection of a Point about a Line
//Projects a point onto a line and calculates the reflection point
template<typename T>
Vector3DType<T> Vector3DType<T>::orthogonalReflection_PointToLine(const Vector3DType& point, 
                                                                  const Vector3DType& lineStart, 
                                                                  const Vector3DType& lineEnd) const {
    Vector3DType lineDirection = formVector(lineStart, lineEnd); // Direction of the line
    Vector3DType pointToStart = formVector(lineStart, point); // Vector from line start to point

    // Projection factor
    T t = dotProduct(pointToStart, lineDirection) / dotProduct(lineDirection, lineDirection);
    Vector3DType projection = lineStart + (lineDirection * t); // Projected point on the line

    // Reflection point is double the distance from the line
    return projection + (projection - point);
}

//Reflection of a Line Segment about Another Line Segment
//Reflects both endpoints of one line segment about another line segment and returns the reflected segment
template<typename T>
typename Vector3DType<T>::ReflectedLineSegment Vector3DType<T>::reflection_LineToLine(const Vector3DType& lineStart1, 
                                                                                       const Vector3DType& lineEnd1, 
                                                                                       const Vector3DType& lineStart2, 
                                                                                       const Vector3DType& lineEnd2) const {
    // Reflect both ends of line1 about line2
    Vector3DType reflectedStart = orthogonalReflection_PointToLine(lineStart1, lineStart2, lineEnd2);
    Vector3DType reflectedEnd = orthogonalReflection_PointToLine(lineEnd1, lineStart2, lineEnd2);
    
    return {reflectedStart, reflectedEnd}; // Return the reflected line segment
}

//Reflection of a Point about a Plane
//Computes the reflection of a point across a defined plane using the plane normal
template<typename T>
Vector3DType<T> Vector3DType<T>::reflection_PointToPlane(const Vector3DType& point, 
                                                          const Vector3DType& planeNormal, 
                                                          const Vector3DType& planePoint) const {
    // Calculate the vector from the plane point to the point
    Vector3DType pointToPlane = formVector(planePoint, point);
    T distance = dotProduct(pointToPlane, planeNormal) / planeNormal.magnitude(); // Distance from point to plane

    // Reflection point is double the distance from the plane
    return point - (planeNormal * (2 * distance));
}

//Reflection of a Line Segment about a Plane
//Reflects both endpoints of a line segment about a specified plane and returns the reflected segment
template<typename T>
typename Vector3DType<T>::ReflectedLineSegment Vector3DType<T>::reflection_LineToPlane(const Vector3DType& lineStart, 
                                                                                          const Vector3DType& lineEnd, 
                                                                                          const Vector3DType& planeNormal, 
                                                                                          const Vector3DType& planePoint) const {
    // Reflect both ends of the line about the plane
    Vector3DType reflectedStart = reflection_PointToPlane(lineStart, planeNormal, planePoint);
    Vector3DType reflectedEnd = reflection_PointToPlane(lineEnd, planeNormal, planePoint);

    return {reflectedStart, reflectedEnd}; // Return the reflected line segment
}

//Reflection of a Plane about Another Plane
//Reflects a plane about another plane. This is represented by reflecting a point on the first plane
template<typename T>
typename Vector3DType<T>::ReflectedLineSegment Vector3DType<T>::reflection_PlaneToPlane(const Vector3DType& planePoint1, 
                                                                                          const Vector3DType& planeNormal1, 
                                                                                          const Vector3DType& planePoint2, 
                                                                                          const Vector3DType& planeNormal2) const {
    // Reflect a point on plane1 about plane2
    Vector3DType arbitraryPointOnPlane1 = planePoint1; // Choose any point on plane1
    Vector3DType reflectedPoint = reflection_PointToPlane(arbitraryPointOnPlane1, planeNormal2, planePoint2);
    
    // For simplicity, the reflected line will be along the normal of plane1
    Vector3DType reflectedEnd = reflectedPoint + planeNormal1; // Extend in the direction of planeNormal1

    return {reflectedPoint, reflectedEnd}; // Return the reflected line segment
}