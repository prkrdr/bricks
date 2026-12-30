#include <numeric>

 #define red {255,0,0,255};
 #define green {0,255,0,255};
 #define blue {0,0,255,255};
 #define yellow {255,255,0,255}
 #define white {255,255,255,255};
 #define black {0,0,0,0};
 #define gray {100,100,100,100};

struct vec3
{
    float x,y,z;
};
struct connection
{
    int a,b;
    color color = {0,0,0,0};
};
struct voxel
{
    float x,y,z;
    color color = {0,0,0,0};
};

// note: points MUST be pushed to verts array in adjacent order!
// pushing two diagonal points will result in errors in rendering
// due to incorrect triangle calculation;
struct face
{
    std::vector<int> verts;
    color color = {0,0,0,0};
};

class Shape{
    public:
    std::vector<voxel> points;
    std::vector<connection> conns;

    //vanity points and vanity connections will alays be drawn behind of other points and connections
    std::vector<voxel> v_points;//v_points are "vanity" points that are treated as blank when assessing rotation
    std::vector<connection> v_conns;
    struct color lColor;

    std::vector<face> faces;
    vec3 centroid;

    Shape()
    {
        lColor = white;
        centroid = {0,0,0};
    }
};

//calculate centroid of given shape for purposes of rotation
vec3 calcCentroid(std::vector<voxel> points)
{
    vec3 c = {0,0,0};
    for(voxel p : points)
    {
        c.x+=p.x;
        c.y+=p.y;
        c.z+=p.z;
    }
    int s = (points).size();
    c.x /= s;
    c.y /= s;
    c.z /= s;
    return c;
}

void rotatePoint(voxel& point, float x, float y, float z)
{
    float nx,ny,nz;//new values
    float rad = 0;

    rad = x;
    ny = std::cos(rad) * point.y - std::sin(rad) * point.z;
    nz = std::sin(rad) * point.y + std::cos(rad) * point.z;
    point.y = ny;
    point.z = nz;

    rad = y;
    nx = std::cos(rad) * point.x + std::sin(rad) * point.z;
    nz = -std::sin(rad) * point.x + std::cos(rad) * point.z;
    point.x = nx;
    point.z = nz;

    rad = z;
    nx = std::cos(rad) * point.x - std::sin(rad) * point.y;
    ny = std::sin(rad) * point.x + std::cos(rad) * point.y;

    point.x = nx;
    point.y = ny;
}

void rotateShape(Shape& s, float x, float y, float z)
{
    vec3 c = {0,0,0};
    c = calcCentroid(s.points);
    for(voxel& p : s.points)
    {
        p.x -= c.x;
        p.y -= c.y;
        p.z -= c.z;
        rotatePoint(p,x, y, z);
        p.x += c.x;
        p.y += c.y;
        p.z += c.z;
    }
    for(voxel& p : s.v_points)
    {
        p.x -= c.x;
        p.y -= c.y;
        p.z -= c.z;
        rotatePoint(p,x, y, z);
        p.x += c.x;
        p.y += c.y;
        p.z += c.z;
    }
}