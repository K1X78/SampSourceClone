#include "game/modelfile.h"
// 0x000ed734
extern __declspec(selectany) const float g_modelCollisionVertexScale = 128.0f;
// 0x000ed738
extern __declspec(selectany) const float g_modelCollisionVertexInvScale = 0.0078125f;
struct ModelCollisionVector
{
    float x, y, z;
};

// 0x000b8b90
DWORD CModelCollisionFile::SetInitialHeaderSize()
{
    size = 0x74;
    return 1;
}

// 0x000b8ba0
DWORD CModelCollisionFile::CalculateGeometryBounds(const CModelGeometry* geometry, float* minimum, float* maximum)
{
    minimum[0] = 100000.0f;
    minimum[1] = 100000.0f;
    minimum[2] = 100000.0f;
    maximum[0] = -100000.0f;
    maximum[1] = -100000.0f;
    maximum[2] = -100000.0f;
    if (!geometry->morph.vertices)
        return 0;
    for (DWORD i = 0; i != (DWORD)geometry->vertexCount; ++i)
    {
        if (((float*)geometry->morph.vertices)[i * 3] < minimum[0])
            minimum[0] = ((float*)geometry->morph.vertices)[i * 3];
        if (((float*)geometry->morph.vertices)[i * 3 + 1] < minimum[1])
            minimum[1] = ((float*)geometry->morph.vertices)[i * 3 + 1];
        if (((float*)geometry->morph.vertices)[i * 3 + 2] < minimum[2])
            minimum[2] = ((float*)geometry->morph.vertices)[i * 3 + 2];
        if (((float*)geometry->morph.vertices)[i * 3] > maximum[0])
            maximum[0] = ((float*)geometry->morph.vertices)[i * 3];
        if (((float*)geometry->morph.vertices)[i * 3 + 1] > maximum[1])
            maximum[1] = ((float*)geometry->morph.vertices)[i * 3 + 1];
        if (((float*)geometry->morph.vertices)[i * 3 + 2] > maximum[2])
            maximum[2] = ((float*)geometry->morph.vertices)[i * 3 + 2];
    }
    return 1;
}

// 0x000b8ca0
DWORD CModelCollisionFile::SetGeometryBounds(const CModelGeometry* geometry)
{
    CalculateGeometryBounds(geometry, bounds.minimum, bounds.maximum);
    memcpy(&radius, geometry->morph.sphere + 3, 4);
    return 1;
}

// 0x000b8cd0
DWORD CModelCollisionFile::BuildGeometry(const CModelGeometry* geometry)
{
    CalculateGeometryBounds(geometry, bounds.minimum, bounds.maximum);
    memcpy(&radius, geometry->morph.sphere + 3, 4);
    if (geometry->morph.hasVertices)
    {
        if (triangles)
        {
            free(triangles);
            triangles = 0;
        }
        triangles = (ModelCollisionTriangle*)calloc(geometry->triangleCount, sizeof(ModelCollisionTriangle));
        triangleCount = geometry->triangleCount;
        for (DWORD i = 0; i != (DWORD)geometry->triangleCount; ++i)
        {
            triangles[i].vertices[0] = ((WORD*)geometry->triangles)[i * 4 + 3];
            triangles[i].vertices[1] = ((WORD*)geometry->triangles)[i * 4];
            triangles[i].vertices[2] = ((WORD*)geometry->triangles)[i * 4 + 1];
            triangles[i].surface = 0;
            triangles[i].lighting = 255;
        }
        if (vertices)
        {
            free(vertices);
            vertices = 0;
        }
        vertices = (ModelCollisionVertex*)calloc(geometry->vertexCount, sizeof(ModelCollisionVertex));
        vertexCount = geometry->vertexCount;
        for (DWORD i = 0; i != (DWORD)geometry->vertexCount; ++i)
        {
            vertices[i].values[0] = (SHORT)(((const float*)geometry->morph.vertices)[i * 3] * g_modelCollisionVertexScale);
            vertices[i].values[1] = (SHORT)(((const float*)geometry->morph.vertices)[i * 3 + 1] * g_modelCollisionVertexScale);
            vertices[i].values[2] = (SHORT)(((const float*)geometry->morph.vertices)[i * 3 + 2] * g_modelCollisionVertexScale);
        }
        return 1;
    }
    return 0;
}

// Group building is disabled; the collision file is saved without groups.
// 0x000b8e60
DWORD CModelCollisionFile::BuildFaceGroups()
{
    return 0;
}

// 0x000b8e70
bool CModelCollisionFile::ContainsVertex(const ModelCollisionVertex* vertex, const ModelCollisionBounds* bounds)
{
    float p[3];
    p[0] = vertex->values[0] * g_modelCollisionVertexInvScale;
    p[1] = vertex->values[1] * g_modelCollisionVertexInvScale;
    p[2] = vertex->values[2] * g_modelCollisionVertexInvScale;
    if (p[0] >= bounds->minimum[0] && p[0] <= bounds->maximum[0] && p[1] >= bounds->minimum[1] && p[1] <= bounds->maximum[1] && p[2] >= bounds->minimum[2] && p[2] <= bounds->maximum[2])
        return true;
    return false;
}

// 0x000b8f20
bool CModelCollisionFile::TriangleHasVertexInBounds(const ModelCollisionTriangle* triangle, const ModelCollisionBounds* bounds)
{
    ModelCollisionVertex* points = vertices;
    if (ContainsVertex(points + triangle->vertices[0], bounds) || ContainsVertex(points + triangle->vertices[1], bounds) ||
        ContainsVertex(points + triangle->vertices[2], bounds))
        return true;
    return false;
}

// 0x000b8f90
void CModelCollisionFile::MinVertex(ModelCollisionVertex* target, const ModelCollisionVertex* value)
{
    if (value->values[0] < target->values[0])
        target->values[0] = value->values[0];
    if (value->values[1] < target->values[1])
        target->values[1] = value->values[1];
    if (value->values[2] < target->values[2])
        target->values[2] = value->values[2];
}

// 0x000b8fd0
void CModelCollisionFile::MaxVertex(ModelCollisionVertex* target, const ModelCollisionVertex* value)
{
    if (value->values[0] > target->values[0])
        target->values[0] = value->values[0];
    if (value->values[1] > target->values[1])
        target->values[1] = value->values[1];
    if (value->values[2] > target->values[2])
        target->values[2] = value->values[2];
}

// 0x000b9150
DWORD CModelCollisionFile::SaveFile(const char* filename, const char* modelName)
{
    CModelFileStream output;
    strncpy(name, modelName, 20);
    SetInitialHeaderSize();
    output.Write(this, HEADER_SIZE);
    DWORD i, offset, count = spheres.GetRecordCount();
    if (count)
    {
        offset = output.GetPosition() - 4;
        sphereCount = (WORD)count;
        for (i = 0; i != count; ++i)
            if (spheres.GetRecord(i))
                output.Write(spheres.GetRecord(i), sizeof(ModelCollisionSphere));
        size += output.GetPosition() - offset - 4;
        sphereOffset = offset;
    }
    count = boxes.GetRecordCount();
    if (count)
    {
        offset = output.GetPosition() - 4;
        boxCount = (WORD)count;
        for (i = 0; i != count; ++i)
            if (boxes.GetRecord(i))
                output.Write(boxes.GetRecord(i), sizeof(ModelCollisionBox));
        size += output.GetPosition() - offset - 4;
        boxOffset = offset;
    }
    if (faceGroupCount)
    {
        offset = output.GetPosition();
        flags |= 8;
        output.Write(faceGroups, faceGroupCount * sizeof(ModelCollisionFaceGroup));
        size += output.GetPosition() - offset;
        output.WriteInt(faceGroupCount);
        size += 4;
    }
    if (triangleCount)
    {
        offset = output.GetPosition() - 4;
        faceCount = (WORD)triangleCount;
        output.Write(triangles, triangleCount * sizeof(ModelCollisionTriangle));
        size += output.GetPosition() - offset - 4;
        faceOffset = offset;
    }
    if (vertexCount)
    {
        offset = output.GetPosition() - 4;
        output.Write(vertices, vertexCount * sizeof(ModelCollisionVertex));
        size += output.GetPosition() - offset - 4;
        vertexOffset = offset;
    }
    output.Reset();
    output.Write(this, HEADER_SIZE);
    output.SaveFile(filename);
    return 1;
}

// 0x000b9470
DWORD CModelCollisionFile::AddSphere(ModelCollisionSphere* sphere)
{
    return spheres.AddRecord(sphere);
}

// 0x000b9480
DWORD CModelCollisionFile::AddBox(ModelCollisionBox* box)
{
    return boxes.AddRecord(box);
}

// 0x000b9490
DWORD CModelCollisionFile::BuildBoxFromGeometry(const CModelGeometry* geometry)
{
    CalculateGeometryBounds(geometry, bounds.minimum, bounds.maximum);
    memcpy(&radius, geometry->morph.sphere + 3, 4);
    ModelCollisionBox* box = (ModelCollisionBox*)calloc(1, sizeof(ModelCollisionBox));
    memcpy(box->bounds.minimum, bounds.minimum, sizeof(bounds.minimum));
    memcpy(box->bounds.maximum, bounds.maximum, sizeof(bounds.maximum));
    box->data[2] = 255;
    box->data[3] = 255;
    box->data[0] = 0;
    AddBox(box);
    return 1;
}
