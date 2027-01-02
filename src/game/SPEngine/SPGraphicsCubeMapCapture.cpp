// src/game/SPEngine/SPGraphicsCubeMapCapture.cpp -- migrated from slice(s) s006e51b0, s006e4210, s006e3f70, s006e3100, s006e2b50, s006e1db0 by tools/migrate/rewrite.py
// Object file: SPEngine/SPGraphicsCubeMapCapture.obj.  Function bodies keep the slice's code; types, members and virtual calls use the
// canonical headers under src/game/include.  Each function keeps its '// @ 0xVA' marker.

#include "game/types.h"
#include "rw/math/vpu/Vector4.h"
#include "cSPMatrix4.h"
#include "SP/cViewer.h"
#include <math.h>
#include <intrin.h>
#include <string.h>
#include "rw/math/fpu/VectorTemplates.h"
#include "EA/Swarm/cIEffectsManager.h"
#include "SP/Accessor.h"
#include "SP/cIModelManager.h"
#include "SP/cIModelWorld.h"
#include "cSPVector3.h"
typedef rw::math::fpu::Vector3Template<float, 0> Vector3;
void* SP_CreateRaster(int, int, int, int, int);  // 0x00761420

// ---- items of slice s006e2b50 begin (TODO(rewrite): local stubs, replace by canonical classes)
typedef unsigned char byte;
struct __declspec(align(16)) AxisVec {
    float x, y, z;
    AxisVec() {}
    AxisVec(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Matrix44 {
    AxisVec xAxis;
    AxisVec yAxis;
    AxisVec zAxis;
    AxisVec wAxis;
    inline __declspec(noinline) Matrix44& Set(const AxisVec& x, const AxisVec& y, const AxisVec& z, const AxisVec& w);   // 0x006e2ae0
};
struct cViewer {
    Matrix44 mCameraToWorldTransform;   // +0x0
    cViewer* UpdateTransforms(float* p);
};
extern "C" double sqrt(double);
// ---- items of slice s006e2b50 end

// ---- items of slice s006e3100 begin (TODO(rewrite): local stubs, replace by canonical classes)
static inline Vector3 V3(float x, float y, float z) { Vector3 v; v.x = x; v.y = y; v.z = z; return v; }
static inline Vector3 Cross(const Vector3& a, const Vector3& b)
{
    return V3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
static inline Vector3 NormalizeSafe(const Vector3& v)
{
    float inv = 1.0f / sqrtf(v.x * v.x + v.y * v.y + v.z * v.z + 1e-8f);
    return V3(v.x * inv, v.y * inv, v.z * inv);
}
static inline Vector3 Neg(const Vector3& v) { return V3(-v.x, -v.y, -v.z); }
struct Xform { float m[4][4]; };
void* operator new(size_t, const char* pName, int flags, unsigned debugFlags, const char* pFile, int line);        // EA 6-arg new (0x00f473a0)
void operator delete(void* p, const char* pName, int flags, unsigned debugFlags, const char* pFile, int line);     // 0x00f47380
struct Handle {                  // {object, id} pair returned by the device; default is {-1,-1}
    void* p; int id;
    Handle() : p((void*)-1), id(-1) {}
};
struct cGfxObject {
    virtual int AddRef();
    virtual int Release();
};
template <class T>
struct Ref {
    T* mp;
    Ref(T* p) : mp(p) { if (mp) mp->AddRef(); }
    ~Ref() { T* const p = mp; if (p) p->Release(); }
    T* get() const { return mp; }
    T* operator->() const { return mp; }
};
struct cVertexLayout : cGfxObject {                                       // 0x20 bytes
    char pad[0x1c];
    cVertexLayout();                                                      // 0x00760c00
    void AddElement(uint32_t a, uint32_t type, uint32_t c);               // 0x00760fd0
};
struct cPipeline : cGfxObject {                                           // 0x140 bytes
    char pad[0x13c];
    cPipeline();                                                          // 0x0076b350
    void Init(Handle* h, cVertexLayout* low, cVertexLayout* middle, cVertexLayout* high,
              int a0, int a1, int a2, int a3, int a4, int a5, int a6);    // 0x0076b460
};
template <int N> struct cMessageSlots {
    uint32_t mSlots[N][2];          // +0x08 one value per 8-byte slot
    uint32_t mnMessage;             // after the slots
    uint32_t mnPad;
    void Set(int slot, uint32_t value) { mSlots[slot][0] = value; }
    cMessageSlots() : mnMessage(0) {}
};
struct cAtomicCount {
    volatile long mValue;
    cAtomicCount() { SetValue(0); }
    long SetValue(long value) { return _InterlockedExchange(&mValue, value); }
};
struct cMessageBase {
    virtual ~cMessageBase();
    virtual int AddRef();
    virtual int Release();
    cAtomicCount mnRefCount;    // +0x04
    cMessageBase() {}
};
struct cBehaviorMessage : cMessageSlots<8>, cMessageBase {
};
struct cCaptureMessage : cBehaviorMessage {                               // vtable 0x01452a38
    virtual ~cCaptureMessage();
};
struct Attr { uint32_t a; uint32_t type; uint32_t c; };
struct Surface { char pad[0xc]; uint16_t w; uint16_t h; };
struct SubmitReq {                                                        // 0x2c bytes
    int one; int z4; char z8; int zc; int z10; uint32_t msgType; cBehaviorMessage* msg;
    void* camera; int z20; int z24; int z28;
};
struct IGfxDevice {
virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual Handle* CreateTarget(Handle* out, int w, int h, int fmt, int levels, int a, int b);   // +0x10
    virtual void v5();
    virtual Surface* Lookup(Handle h);                                    // +0x18
virtual void w7(); virtual void w8(); virtual void w9(); virtual void w10(); virtual void w11(); virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16(); virtual void w17();
    virtual void SetName(Handle h, const char* name);                     // +0x48
};
struct IGfxService {
virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void* Layer(unsigned int id) /* +0x58 */; virtual void s23(); virtual void s24(); virtual void s25();
    virtual int GetAttrCount();                                           // +0x68
    virtual void s27();
    virtual Attr* GetAttr(int i);                                         // +0x70
    virtual void s29();
    virtual void Submit(cPipeline* p, int zero, SubmitReq* req);          // +0x78
};
extern "C" IGfxService* Renderer_0067dd50() throw(...);                                            // 0x0067dd50
extern "C" IGfxDevice*  GraphicsSystem_0067dda0() throw(...);                                             // 0x0067dda0
static inline bool SkipAttrType(uint32_t t)
{
    return t == 0x11 || t == 0x22 || t == 0x1a || t == 0x1f || t == 0x23 || t == 0x1d || t == 0x1e ||
           t == 0x16 || t == 3 || t == 4 || t == 5 || t == 0x12 || t == 0x13 || t == 0x21;
}
// ---- items of slice s006e3100 end

// ---- items of slice s006e4210 begin (TODO(rewrite): local stubs, replace by canonical classes)
void* operator new(unsigned size, const char* pName, int flags, unsigned debugFlags, const char* pFile, int line);   // 0x00f473a0
struct TargetHandle { unsigned a, b; };               // render-target id pair (two dwords)
struct TargetInfo { char pad[0xc]; unsigned short width, height; };   // +0xc / +0xe
struct IGraphicsDevice {                              // FUN_0067dda0
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual TargetHandle* CreateTarget(TargetHandle* out, unsigned w, unsigned h, int format,
                                       int a, int b, int c);        // +0x10 (slot 4)
    virtual void s5();
    virtual TargetInfo* GetTargetInfo(unsigned a, unsigned b);      // +0x18 (slot 6)
    virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void SetTargetName(unsigned a, unsigned b, const char* name);   // +0x48 (slot 18)
};
struct RenderQueueEntry { unsigned a; unsigned kind; unsigned c; };
struct CaptureCommand;                                // 0x24 bytes (0x0076b660 / 0x0076b720)
struct RefCountedAt8_s760ea0;
struct BObjFns {                            // 0x20 bytes (ctor 0x00760c00)
    BObjFns();                              // 0x00760c00
    virtual int AddRef();                             // +0
    virtual int Release();                            // +4
    void SetLayer(RefCountedAt8_s760ea0* a, unsigned kind, unsigned c);   // 0x00760fd0
};
struct CaptureCommand {                               // ctor 0x0076b660 (D660)
    CaptureCommand();                                 // 0x0076b660
    virtual int AddRef();                             // +0
    virtual int Release();                            // +4
    char pad[0x20];
    void Init(unsigned face, unsigned target, TargetHandle* handle, BObjFns* fx,
              int arg8);                              // 0x0076b720 (Ctor76b720)
};
struct QueueItem {                                    // command record (0x2c bytes)
    unsigned mKind;                                   // +0 = 1
    unsigned mZero4;                                  // +4
    unsigned char mFlag;                              // +8
    unsigned mTypeId;                                 // +0xc
    cMessageBase* mMsgA;                              // +0x10
    unsigned mId2;                                    // +0x14
    cMessageBase* mMsgB;                              // +0x18
    unsigned mTarget;                                 // +0x1c
    unsigned mZero20, mZero24, mZero28;
};
struct IRenderQueue {                                 // FUN_0067dd50
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual int GetEntryCount();                      // +0x68 (slot 26)
    virtual void s27();
    virtual RenderQueueEntry* GetEntry(int i);        // +0x70 (slot 28)
    virtual void s29();
    virtual void Submit(CaptureCommand* cmd, int zero, QueueItem* item);   // +0x78 (slot 30)
};
struct cViewer_s006e_4210 {                                      // stack object; only the transform is used
    float m[16];
    __forceinline float* UpdateTransforms(const float* p)  // 0x006e3000 (returns this)
    { return (float*)((cViewer*)this)->UpdateTransforms((float*)p); }
};
__declspec(noinline) Matrix44& Matrix44Multiply(Matrix44& out, const Matrix44& lhs, const Matrix44& rhs);   // 0x006e3f70 (cdecl, returns out)
namespace SP {
void CaptureCubeMap(int* pOut, float* pPosition, float* pRotation,
                    unsigned short size, int arg5, int arg6, bool flip, int arg8);  // namespace SP
}
    void* operator new(unsigned int, const char* pName, int flags, unsigned debugFlags, const char* pFile, int line); // 0x00f473a0
// ---- items of slice s006e4210 end

// ---- items of slice s006e51b0 begin (TODO(rewrite): local stubs, replace by canonical classes)
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
extern "C" __declspec(nothrow) void* __cdecl memset(void*, int, unsigned int);
extern "C" __declspec(dllimport) int __cdecl fprintf(void*, const char*, ...);
extern "C" __declspec(dllimport) void* __cdecl fopen(const char*, const char*);
extern "C" __declspec(dllimport) int __cdecl fclose(void*);
const wchar_t* GetBasePath();   // 0x00688cf0
extern wchar_t gEmptyString16[];
#pragma function(memcpy)
__declspec(nothrow) void __cdecl operator delete[](void*);   // 0xf47380
void* operator new[](unsigned int n, const char* pName, int flags, unsigned debugFlags, const char* pFile, int line);   // 0xf473a0
struct Vec4 { float v[4]; };
struct CoeffRef { const void* p; int i; };
namespace rw { namespace graphics {
class RasterReceiver {
public:
    int FillSpriteTexture(void* pixels, unsigned int bytes, unsigned char level);   // 0x011f0440
};
} }
struct CubeFace {
    char pad[0x12];
    unsigned char face;
    __forceinline void SetFace(int n) { face = (unsigned char)n; }
    __forceinline void FillSpriteTexture(void* pixels, unsigned int bytes, int zero)   // 0x11f0440
    { ((rw::graphics::RasterReceiver*)this)->FillSpriteTexture(pixels, bytes, zero); }
};
struct EStr {
    char *b, *e, *c;
    int allocator;
    EStr() { b = &(*(char*)&gEmptyString16); e = &(*(char*)&gEmptyString16); c = &(*(char*)&gEmptyString16) + 1; }
    ~EStr()
    {
        if (c - b > 1 && b) {
            operator delete[](b);
        }
    }
};
EStr ConvertToString8(const wchar_t* text, int length);                             // 0x93c440
struct BasicString8;
BasicString8* __cdecl StrSprintf(BasicString8* self, const char* fmt, ...);  // 0x472fe0
// ---- items of slice s006e51b0 end

// inline, so that callers are compiled without knowing what the body reads and writes
// @ 0x006e2ae0
Matrix44& Matrix44::Set(const AxisVec& x, const AxisVec& y, const AxisVec& z, const AxisVec& w)
{
    xAxis = x;
    yAxis = y;
    zAxis = z;
    wAxis = w;
    return *this;
}

// @ 0x006e2b50
// Projects one face of an RGBA cube map onto five bands of spherical harmonics, brighter within one unit of
// (px, py, pz).
void SP_AddColourSample(float* colour, int bands, float* dir, float* shOut);   // 0x007948d0
inline rw::math::vpu::Vector4::Vector4() {}
namespace SP {
static __forceinline __m128 SplatLanes(float f) { return _mm_set_ps(f, f, f, f); }
static __forceinline __m128 SplatLane(float f) { return _mm_set1_ps(f); }
static __forceinline __m128 WithLane(__m128 v, __m128 source, int lane, int sourceLane) { v.m128_f32[lane] = source.m128_f32[sourceLane]; return v; }
static __forceinline void SetX(rw::math::vpu::Vector4& v, float f) { v.mV = WithLane(v.mV, SplatLanes(f), 0, 0); }
static __forceinline void SetY(rw::math::vpu::Vector4& v, float f) { v.mV = WithLane(v.mV, SplatLanes(f), 1, 0); }
static __forceinline void SetZ(rw::math::vpu::Vector4& v, float f) { v.mV = WithLane(v.mV, SplatLanes(f), 2, 0); }
static __forceinline void SetW(rw::math::vpu::Vector4& v, float f) { v.mV = WithLane(v.mV, SplatLanes(f), 3, 0); }

void PrefilterCube(rw::math::vpu::Vector4 * dst, int size, int face, unsigned char const * pixels, float px, float py, float pz, bool flag)
{
    float dirX, dirY, dirZ;
    rw::math::vpu::Vector4 colour;
    for (int y = 0; y < size; ++y) {
        const float v = ((float)y - (float)size * 0.5f) / ((float)size * 0.5f);
        const float v2 = v * v;
        for (int x = 0; x < size; ++x) {
            const float u = ((float)x - (float)size * 0.5f) / ((float)size * 0.5f);
            const float u2 = u * u;
            if (face == 0 || face == 2) {
                dirX = (dirY = 1.0f / sqrtf(u2 + v2 + 1.0f)) * v;
                dirZ = dirY * u;
                if (face == 2) { dirY = -dirY; dirX = -dirX; }
            }
            if (face == 1 || face == 3) {
                dirY = -((dirX = 1.0f / sqrtf(u2 + v2 + 1.0f)) * v);
                dirZ = dirX * u;
                if (face == 3) { dirX = -dirX; dirY = -dirY; }
            }
            if (face == 4 || face == 5) {
                dirX = (dirZ = 1.0f / sqrtf(u2 + v2 + 1.0f)) * v;
                dirY = -(dirZ * u);
                if (face == 5) { dirZ = -dirZ; dirY = -dirY; }
            }
            const unsigned char* texel = pixels + y * size + x;
            const float x2 = dirX * dirX, y2 = dirY * dirY;
            const float weight = 4.0f / ((x2 + y2 + 1.0f) * (x2 + y2 + 1.0f) / sqrtf(x2 + y2 + 1.0f) * (float)(size * size));
            SetZ(colour, texel[0] / 255.0f);
            SetY(colour, texel[1] / 255.0f);
            SetX(colour, texel[2] / 255.0f);
            SetW(colour, texel[3] / 255.0f);
            if (flag) {
                const float dx = fabsf(dirX - px), dy = fabsf(dirY - py), dz = fabsf(dirZ - pz);
                float distance = sqrtf(dx * dx + dy * dy + dz * dz);
                if (distance < 1.0f) {
                    const float amount = 1.0f - distance;
                    const __m128 boost = _mm_load1_ps(&amount);
                    rw::math::vpu::Vector4 brightened;
                    brightened.mV = colour.mV;
                    brightened.mV = WithLane(brightened.mV, _mm_add_ps(SplatLane(colour.mV.m128_f32[0]), boost), 0, 0);
                    brightened.mV = WithLane(brightened.mV, _mm_add_ps(SplatLane(colour.mV.m128_f32[1]), boost), 1, 1);
                    brightened.mV = WithLane(brightened.mV, _mm_add_ps(SplatLane(colour.mV.m128_f32[2]), boost), 2, 2);
                    colour.mV = brightened.mV;
                }
            }
            colour.mV = _mm_mul_ps(SplatLane(weight), colour.mV);
            Vector3 dir;
            dir.x = dirX;
            dir.y = dirY;
            dir.z = dirZ;
            SP_AddColourSample(colour.mV.m128_f32, 5, &dir.x, (float*)dst);
        }
    }
}
}  // namespace SP

// @ 0x006e3000
// Retail fills a stack temporary with the 12 axis components and then copies the whole 4x4 into
// the viewer, so the w lanes of the viewer get whatever the temporary's w lanes hold -- they are
// never written (the copy at 0x006e3040 loads the untouched stack slot). EAX holds `this`.
__declspec(noinline) cViewer* cViewer::UpdateTransforms(float* p)
{
    mCameraToWorldTransform.xAxis = AxisVec(p[0], p[1], p[2]);
    mCameraToWorldTransform.yAxis = AxisVec(p[3], p[4], p[5]);
    mCameraToWorldTransform.zAxis = AxisVec(p[6], p[7], p[8]);
    mCameraToWorldTransform.wAxis = AxisVec(p[9], p[10], p[11]);
    return this;
}

typedef cSPVector3 Vec3;
static __forceinline Vec3 operator+(const Vec3& a, const Vec3& b) { return Vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
static __forceinline Vec3 operator*(const Vec3& a, const float& s) { return Vec3(a.x * s, a.y * s, a.z * s); }
static __forceinline Vec3 operator-(const Vec3& v) { return Vec3(-v.x, -v.y, -v.z); }
static __forceinline bool SameDirection(const Vec3& a, const Vec3& b) { const float x = a.x; const float y = a.y; return x == b.x && y == b.y && a.z == b.z; }
static __forceinline bool IsDirection(Vec3 a, const Vec3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static __forceinline void Negate(Vec3& v) { v.x = -v.x; v.y = -v.y; v.z = -v.z; }
static __forceinline Vec3& operator+=(Vec3& a, const Vec3& b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
static __forceinline Vec3 Cross(const Vec3& a, const Vec3& b) { return Vec3(a.y * b.z - a.z * b.y, b.x * a.z - b.z * a.x, b.y * a.x - b.x * a.y); }
static __forceinline float Length(Vec3 v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
static __forceinline float SquaredLength(const Vec3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
static __forceinline Vec3 Normalize(Vec3 v) { const float length = sqrtf(SquaredLength(v) + 1e-8f); const float s = 1.0f / length; return Vec3(v.x * s, v.y * s, v.z * s); }
static __forceinline Vec3 NormalizeCopy(Vec3 v) { const float s = 1.0f / sqrtf(SquaredLength(v) + 1e-8f); v.x *= s; v.y *= s; v.z *= s; return v; }
struct __declspec(align(16)) AxisRow { float x, y, z; AxisRow() {} AxisRow(const Vec3& v) : x(v.x), y(v.y), z(v.z) {} };
struct CameraMatrix {
    AxisRow x, y, z, w;
    CameraMatrix(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d) : x(a), y(b), z(c), w(d) {}
};

// @ 0x006e3100
// Draws the scene around a point into the six faces of a cube map: one camera and one message for each face.
void CaptureSceneViews(int self, SP::cViewer** cameras, float radius, cSPVector3 center, uint16_t size, char flip, int p9, int p10, int p11)
{
    IRenderQueue* const service = (IRenderQueue*)Renderer_0067dd50();
    IGraphicsDevice* const device = (IGraphicsDevice*)GraphicsSystem_0067dda0();

    TargetHandle target;
    target.a = (unsigned)-1;
    target.b = (unsigned)-1;
    TargetHandle created;
    const TargetHandle* const handle = device->CreateTarget(&created, size, size, 0x16, 1, -1, 0);
    target.a = handle->a;
    target.b = handle->b;
    device->SetTargetName(handle->a, handle->b, "CubemapCapture");
    TargetInfo* const surface = device->GetTargetInfo(target.a, target.b);
    rw::graphics::Raster* const raster = (rw::graphics::Raster*)SP_CreateRaster(size, size, 1, 2, 0x4b);

    const float halfSize = radius * 0.5f;
    const float farClip = radius * 2.0f;
    const float distance = radius * 2.0f;
    int face = 0;
    SP::cViewer** camera = cameras;
    for (int i = 0; i < 6; ++i, ++face, ++camera) {
        (*camera)->SetFarClip(farClip);

        Vec3 direction;
        switch (face) {
        case 0: direction = Vec3(1.0f, 0.0f, 0.0f); break;
        case 1: direction = Vec3(-1.0f, 0.0f, 0.0f); break;
        case 2: direction = Vec3(0.0f, 0.0f, -1.0f); break;
        case 3: direction = Vec3(0.0f, 0.0f, 1.0f); break;
        case 4: direction = Vec3(0.0f, 1.0f, 0.0f); break;
        case 5: direction = Vec3(0.0f, -1.0f, 0.0f); break;
        }

        const Vec3 forward = Normalize(direction);

        // across the view direction: from the y axis, or from x for the two faces that look along z
        Vec3 side;
        if (!IsDirection(direction, Vec3(0.0f, 0.0f, 1.0f)) && !IsDirection(direction, Vec3(0.0f, 0.0f, -1.0f)))
            side = Normalize(Cross(direction, Vec3(0.0f, 1.0f, 0.0f)));
        else
            side = Normalize(Cross(direction, Vec3(1.0f, 0.0f, 0.0f)));
        if (Length(side) < 1e-06f) {
            if (IsDirection(direction, Vec3(0.0f, 1.0f, 0.0f)))
                side = Vec3(0.0f, 0.0f, -1.0f);
            else
                side = Vec3(0.0f, 0.0f, 1.0f);
        }

        Vec3 up;
        if (!SameDirection(direction, Vec3(0.0f, -1.0f, 0.0f)) && !SameDirection(direction, Vec3(1.0f, 0.0f, 0.0f)))
            up = Normalize(Cross(side, forward));
        else {
            Vec3 opposite = Normalize(Cross(side, forward));
            opposite.x = -opposite.x;
            opposite.y = -opposite.y;
            opposite.z = -opposite.z;
            up = opposite;
        }
        Vec3 right = -NormalizeCopy(Cross(up, forward));
        if (flip)
            Negate(right);

        Vec3 position(center);
        position += direction * distance;
        const Vec3 down = -up;
        const Vec3 back = -forward;
        const CameraMatrix transform(down, right, back, position);
        SP::cViewer* const viewer = (*camera);
        viewer->SetCameraToWorldFromBasis((float*)&transform);
        viewer->SetDepthRaster(raster);
        viewer->SetViewport(0, 0, surface->width, surface->height);
        viewer->SetViewWindow(halfSize, halfSize);
        const float clear[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        viewer->SetClearColor(*(const cSPColorRGBA*)clear);
        viewer->SetRenderType(p10, 0);
        viewer->Clear(7);

        Ref<cBehaviorMessage> message(new("Graphics", 0, 0, 0, 0) cCaptureMessage);
        message->Set(0, face);
        message->Set(1, target.b);
        message->Set(2, target.a);
        message->Set(3, p9);
        message->Set(4, self);
        message->Set(5, p11);
        message->Set(6, (uint32_t)raster);

        Ref<cVertexLayout> lowLayout(new("Graphics", 0, 0, 0, 0) cVertexLayout);
        Ref<cVertexLayout> middleLayout(new("Graphics", 0, 0, 0, 0) cVertexLayout);
        Ref<cVertexLayout> highLayout(new("Graphics", 0, 0, 0, 0) cVertexLayout);
        Ref<cPipeline> pipeline(new("Graphics", 0, 0, 0, 0) cPipeline);

        const int count = service->GetEntryCount();
        for (int i = 0; i < count; i++) {
            RenderQueueEntry* const entry = service->GetEntry(i);
            const unsigned kind = entry->kind;
            if (!SkipAttrType(kind)) {
                if (kind < 8) {
                    const unsigned a = entry->a;
                    lowLayout->AddElement(a, kind, entry->c);
                } else if (kind == 8) {
                    const unsigned a = entry->a;
                    middleLayout->AddElement(a, kind, entry->c);
                } else if (kind <= 0x1a) {
                    const unsigned a = entry->a;
                    highLayout->AddElement(a, kind, entry->c);
                }
            }
        }

        pipeline->Init((Handle*)&target, lowLayout.get(), middleLayout.get(), highLayout.get(), 0, 1, 0, 0, 0, 2, 0);
        message->Set(7, (uint32_t)pipeline.get());

        SubmitReq request;
        request.one = 1;
        request.z4 = 0;
        request.zc = 0;
        request.z10 = 0;
        request.z20 = 0;
        request.z24 = 0;
        request.z28 = 0;
        request.z8 = 0;
        request.msg = message.get();
        request.msgType = 0x1c9127b;
        request.camera = (*camera);
        service->Submit((CaptureCommand*)pipeline.get(), 0, (QueueItem*)&request);
    }
}

// Rows of a matrix are scaled by a reference to the factor, and the first product is written out per component.
static inline AxisVec operator*(const AxisVec& v, const float& s) { AxisVec r; r.x = v.x * s; r.y = v.y * s; r.z = v.z * s; return r; }
static inline AxisVec& operator+=(AxisVec& v, const AxisVec& a) { v.x += a.x; v.y += a.y; v.z += a.z; return v; }
static inline AxisVec TransformVector(const AxisVec& v, const Matrix44& m)
{
    AxisVec r;
    r.x = m.xAxis.x * v.x;
    r.y = m.xAxis.y * v.x;
    r.z = m.xAxis.z * v.x;
    r += m.yAxis * v.y;
    r += m.zAxis * v.z;
    return r;
}
static inline AxisVec TransformPoint(const AxisVec& v, const Matrix44& m)
{
    AxisVec r;
    r.x = m.xAxis.x * v.x;
    r.y = m.xAxis.y * v.x;
    r.z = m.xAxis.z * v.x;
    r += m.yAxis * v.y;
    r += m.zAxis * v.z;
    r += m.wAxis;
    return r;
}

// @ 0x006e3f70
Matrix44& Matrix44Multiply(Matrix44& out, const Matrix44& lhs, const Matrix44& rhs)
{
    out.Set(TransformVector(lhs.xAxis, rhs), TransformVector(lhs.yAxis, rhs), TransformVector(lhs.zAxis, rhs),
            TransformPoint(lhs.wAxis, rhs));
    return out;
}

#pragma intrinsic(memcpy)
struct cMessage1 : cMessageSlots<1>, cMessageBase { virtual ~cMessage1(); };      // 0x18 bytes
struct cMessage4 : cMessageSlots<4>, cMessageBase { virtual ~cMessage4(); };      // 0x30 bytes
static __forceinline bool SkipCubeMapKind(unsigned kind) { return kind == 0x11 || kind == 0x22 || kind == 0x1a || kind == 0x1f || kind == 0x23 || kind == 0x1e; }
// @ 0x006e4210
// Draws the surroundings of a point into the six faces of a cube map, turned by a rotation.
void SP::CaptureCubeMap(int* pOut, float* pPosition, float* pRotation, unsigned short size, int arg5, int arg6, bool flip, int arg8)
{
    IRenderQueue* const service = (IRenderQueue*)Renderer_0067dd50();
    IGraphicsDevice* const device = (IGraphicsDevice*)GraphicsSystem_0067dda0();

    TargetHandle target;
    target.a = (unsigned)-1;
    target.b = (unsigned)-1;
    TargetHandle created;
    const TargetHandle* const handle = device->CreateTarget(&created, size, size, 0x16, 1, -1, 0);
    target.a = handle->a;
    target.b = handle->b;
    device->SetTargetName(handle->a, handle->b, "CubemapCapture");
    TargetInfo* const surface = device->GetTargetInfo(target.a, target.b);
    int face = 0;
    int* camera = pOut;
    for (int i = 0; i < 6; ++i, ++face, ++camera) {
        Vec3 direction;
        switch (face) {
        case 0: direction = Vec3(1.0f, 0.0f, 0.0f); break;
        case 1: direction = Vec3(-1.0f, 0.0f, 0.0f); break;
        case 2: direction = Vec3(0.0f, 0.0f, 1.0f); break;
        case 3: direction = Vec3(0.0f, 0.0f, -1.0f); break;
        case 4: direction = Vec3(0.0f, 1.0f, 0.0f); break;
        case 5: direction = Vec3(0.0f, -1.0f, 0.0f); break;
        }

        const Vec3 forward = Normalize(direction);
        Vec3 side;
        if (!IsDirection(direction, Vec3(0.0f, 0.0f, 1.0f)) && !IsDirection(direction, Vec3(0.0f, 0.0f, -1.0f)))
            side = Normalize(Cross(direction, Vec3(0.0f, 1.0f, 0.0f)));
        else
            side = Normalize(Cross(direction, Vec3(1.0f, 0.0f, 0.0f)));
        if (Length(side) < 1e-06f) {
            if (IsDirection(direction, Vec3(0.0f, 1.0f, 0.0f)))
                side = Vec3(0.0f, 0.0f, -1.0f);
            else
                side = Vec3(0.0f, 0.0f, 1.0f);
        }
        Vec3 up;
        if (!IsDirection(direction, Vec3(0.0f, -1.0f, 0.0f)) && !IsDirection(direction, Vec3(1.0f, 0.0f, 0.0f)))
            up = Normalize(Cross(side, forward));
        else {
            const Vec3 opposite = Normalize(Cross(side, forward));
            up.x = -opposite.x;
            up.y = -opposite.y;
            up.z = -opposite.z;
        }
        Vec3 right = -Normalize(Cross(up, forward));
        if (flip) {
            right.x = -right.x;
            right.y = -right.y;
            right.z = -right.z;
        }
        const Vec3 down = -up;
        const Vec3 back = -forward;
        CameraMatrix transform(down, right, back, Vec3(pPosition[0], pPosition[1], pPosition[2]));
        // the rotation as three rows, no translation; the product is written back into it
        const float y = pRotation[1];
        const float x = pRotation[0];
        const float z = pRotation[2];
        const float w = pRotation[3];
        const float yy = y * y;
        const float zz = z * z;
        const float xy = x * y;
        const float xz = x * z;
        const float zy = y * z;
        const float wx = x * w;
        const float wy = y * w;
        const float wz = z * w;
        const float xx = x * x;
        float basis[16];
        basis[0] = 1.0f - 2.0f * (yy + zz);
        basis[1] = 2.0f * (xy + wz);
        basis[2] = 2.0f * (xz - wy);
        basis[3] = 2.0f * (xy - wz);
        basis[4] = 1.0f - 2.0f * (xx + zz);
        basis[5] = 2.0f * (zy + wx);
        basis[6] = 2.0f * (xz + wy);
        basis[7] = 2.0f * (zy - wx);
        basis[8] = 1.0f - 2.0f * (xx + yy);
        basis[9] = 0.0f;
        basis[10] = 0.0f;
        basis[11] = 0.0f;
        Matrix44 rotated;
        Matrix44& result = Matrix44Multiply(*(Matrix44*)&basis, *(Matrix44*)&transform, *(Matrix44*)((::cViewer*)&rotated)->UpdateTransforms((float*)&basis));
        *(Matrix44*)&transform = result;
        SP::cViewer* const viewer = (SP::cViewer*)*camera;
        viewer->SetCameraToWorldFromBasis((float*)&transform);
        viewer->SetViewport(0, 0, surface->width, surface->height);
        const float clear[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        viewer->SetClearColor(*(const cSPColorRGBA*)clear);

        Ref<cMessage1> viewMessage(new("Graphics", 0, 0, 0, 0) cMessage1);
        viewMessage->Set(0, *camera);
        Ref<cMessage4> message(new("Graphics", 0, 0, 0, 0) cMessage4);
        message->Set(0, face);
        message->Set(1, target.b);
        message->Set(2, target.a);
        Ref<cVertexLayout> layout(new("Graphics", 0, 0, 0, 0) cVertexLayout);
        SP::EffectsManager()->DoUpdate(0.0f, 0.0f);
        const int count = service->GetEntryCount();
        for (int j = 0; j < count; j++) {
            RenderQueueEntry* const entry = service->GetEntry(j);
            const unsigned kind = entry->kind;
            if (!SkipCubeMapKind(kind))
            {
                const unsigned a = entry->a;
                layout->AddElement(a, kind, entry->c);
            }
        }
        Ref<CaptureCommand> command(new("Graphics", 0, 0, 0, 0) CaptureCommand);
        command->Init(face, *camera, &target, (BObjFns*)layout.get(), arg8);
        message->Set(3, (uint32_t)command.get());
        QueueItem request;
        request.mKind = 1;
        request.mZero4 = 0;
        request.mZero20 = 0;
        request.mZero24 = 0;
        request.mZero28 = 0;
        request.mFlag = 0;
        request.mTypeId = 0x12d74a2;
        request.mMsgA = viewMessage.get();
        request.mMsgB = message.get();
        request.mId2 = 0x1c91276;
        request.mTarget = *camera;
        service->Submit(command.get(), 0, &request);
    }
}
#pragma function(memcpy)

inline float VectorLength(const float& x, const float& y, const float& z) { return sqrtf(z * z + y * y + x * x + 1e-8f); }
inline CoeffRef Coeff(const Vec4& v, int i) { CoeffRef r = { &v, i }; return r; }

// @ 0x006e51b0
extern "C" void SP_SHFromCubeMap(CubeFace* tex, int size, bool dump, const char* name, bool clamp, cSPVector3 lightDir) throw(...)
{
    int faceMap[6] = { 5, 1, 4, 0, 3, 2 };
    __declspec(align(16)) Vec4 coeffs[25];
    memset(coeffs, 0, sizeof(coeffs));

    const float x = lightDir.x;
    const float length = VectorLength(x, lightDir.y, lightDir.z);
    const float scale = 1.0f / length;
    const float nx = x * scale, ny = lightDir.y * scale, nz = lightDir.z * scale;
    Vector3 unit;
    unit.x = nx;
    unit.y = ny;
    unit.z = nz;
    (Vector3&)lightDir = unit;

    if (tex) {
        for (short f = 0; f < 6; ++f) {
            void* pix = operator new[](size * size * 4, "Graphics", 0, 0, 0, 0);
            tex->SetFace(faceMap[f]);
            tex->FillSpriteTexture(pix, size * size * 4, 0);
            SP::PrefilterCube((rw::math::vpu::Vector4*)coeffs, size, f, (const unsigned char*)pix,
                              lightDir.x, lightDir.y, lightDir.z, clamp);
            if (pix)
                operator delete[](pix);
        }
    }

    Renderer_0067dd50()->Layer(13);
    SP::ModelManager()->GetDefaultWorld()->GetLightingWorld((SP::cIModelWorld::tDrawSet)0);

    if (dump) {
        EStr dir = ConvertToString8(GetBasePath(), -1);
        EStr path;
        StrSprintf((BasicString8*)&path, "%s%s.txt", dir.b, name);
        void* f = fopen(path.b, "w");
        if (f) {
            fprintf(f, "\n         Lighting Coefficients\n\n");
            fprintf(f, "(l,m)       RED        GREEN     BLUE\n");
            int index = 0;
            for (int l = 0; l < 5; ++l) {
                for (int m = -l; m < l + 1; ++m) {
                    fprintf(f, "  setc ct_%d%d (%9.6f, %9.6f, %9.6f)\n", l, l + m,
                            Coeff(coeffs[index], 0), Coeff(coeffs[index], 1), Coeff(coeffs[index], 2));
                    ++index;
                }
            }
            fclose(f);
        }
    }
}
