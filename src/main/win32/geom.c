
typedef struct PsxMatrix PsxMatrix;
typedef struct PsxSVector PsxSVector;
typedef struct PsxVector PsxVector;
typedef struct PsxRow PsxRow;
extern int win32_matrix_stack_depth;
extern int win32_cosine_table[];
extern int win32_sine_table[];

struct PsxMatrix {
    short m[3][3];
    int t[3];
};

struct PsxSVector {
    short vx;
    short vy;
    short vz;
    short pad;
};

struct PsxVector {
    int vx;
    int vy;
    int vz;
    int pad;
};

extern PsxMatrix win32_geometry_matrix;

void sub_4898E0(void)
{
    double pi;
    int i;

    win32_matrix_stack_depth = 0;
    pi = atan(1) * 4;
    for (i = 0; i < 4096; i++) {
        win32_cosine_table[i] = cos(i * pi / 2048) * 4096;
    }
    for (i = 0; i < 4096; i++) {
        win32_sine_table[i] = sin(i * pi / 2048) * 4096;
    }
}

PsxMatrix* sub_4899A0(PsxMatrix* m0, PsxMatrix* m1, PsxMatrix* m2)
{
    int i;
    int j;
    int k;
    int sum;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            sum = 0;
            for (k = 0; k < 3; k++) {
                sum += m0->m[i][k] * m1->m[k][j];
            }
            m2->m[i][j] = sum >> 12;
        }
    }
    return m2;
}

PsxMatrix* sub_489A40(PsxMatrix* m0, PsxMatrix* m1)
{
    sub_4899A0(m0, m1, &win32_geometry_matrix);
    return m0;
}

PsxVector* sub_489A60(PsxMatrix*, PsxSVector*, PsxVector*);
PsxVector* sub_489AF0(PsxSVector*, PsxVector*);
PsxMatrix* sub_489B10(PsxSVector*, PsxMatrix*);
PsxMatrix* sub_489B80(PsxSVector*, PsxMatrix*);
PsxMatrix* sub_489BF0(PsxSVector*, PsxMatrix*);
PsxMatrix* sub_489E70(PsxMatrix*, PsxVector*);
PsxMatrix* sub_489E90(PsxMatrix*, PsxMatrix*);
void sub_489ED0(PsxMatrix*);
void sub_489F00(PsxMatrix*);
void sub_489F20(void);
void sub_489F50(void);
void sub_489F80(int, int);
void sub_489FA0(int);
int sub_489FB0(PsxSVector*, int*, int*, int*);
void sub_48A030(PsxSVector*, PsxVector*, int*);
int sub_48A080(PsxSVector*, PsxSVector*, PsxSVector*, PsxSVector*, int*, int*, int*, int*, int*, int*);

PsxVector* sub_489A60(PsxMatrix* m, PsxSVector* v, PsxVector* r)
{
    r->vx = (v->vx * m->m[0][0] + m->m[0][1] * v->vy + m->m[0][2] * v->vz) >> 12;
    r->vy = (m->m[1][0] * v->vx + m->m[1][1] * v->vy + m->m[1][2] * v->vz) >> 12;
    r->vz = (m->m[2][0] * v->vx + m->m[2][1] * v->vy + m->m[2][2] * v->vz) >> 12;
    return r;
}

PsxVector* sub_489AF0(PsxSVector* v, PsxVector* r)
{
    sub_489A60(&win32_geometry_matrix, v, r);
    return r;
}

PsxMatrix* sub_489C60(int angle, PsxMatrix* m);
PsxMatrix* sub_489D10(int angle, PsxMatrix* m);
PsxMatrix* sub_489DC0(int angle, PsxMatrix* m);
int sub_48A0F0(int angle);
int sub_48A110(int angle);

PsxMatrix* sub_489B10(PsxSVector* r, PsxMatrix* m)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (j == i) {
                m->m[i][j] = 0x1000;
            } else {
                m->m[i][j] = 0;
            }
        }
    }
    sub_489DC0(r->vz, m);
    sub_489D10(r->vy, m);
    sub_489C60(r->vx, m);
    return m;
}

PsxMatrix* sub_489B80(PsxSVector* r, PsxMatrix* m)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (j == i) {
                m->m[i][j] = 0x1000;
            } else {
                m->m[i][j] = 0;
            }
        }
    }
    sub_489DC0(r->vz, m);
    sub_489C60(r->vx, m);
    sub_489D10(r->vy, m);
    return m;
}

PsxMatrix* sub_489BF0(PsxSVector* r, PsxMatrix* m)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (j == i) {
                m->m[i][j] = 0x1000;
            } else {
                m->m[i][j] = 0;
            }
        }
    }
    sub_489C60(r->vx, m);
    sub_489D10(r->vy, m);
    sub_489DC0(r->vz, m);
    return m;
}

struct PsxRow {
    short v[3];
};

extern int sub_489C60_pad0;
extern int sub_489C60_pad1;
extern int sub_489C60_pad2;
PsxMatrix* sub_489C60(int angle, PsxMatrix* m)
{
    PsxMatrix t;
    int c;
    int s;
    int j;

    t = *m;
    c = sub_48A0F0(angle);
    s = sub_48A110(angle);
    *(PsxRow*)m->m[0] = *(PsxRow*)t.m[0];
    for (j = 0; j < 3; j++) {
        m->m[1][j] = (t.m[1][j] * c - t.m[2][j] * s) >> 12;
    }
    for (j = 0; j < 3; j++) {
        m->m[2][j] = (t.m[1][j] * s + t.m[2][j] * c) >> 12;
    }
    return m;
}

extern int sub_489D10_pad0;
extern int sub_489D10_pad1;
extern int sub_489D10_pad2;
extern int sub_489D10_pad3;
extern int sub_489D10_pad4;
PsxMatrix* sub_489D10(int angle, PsxMatrix* m)
{
    PsxMatrix t;
    int c;
    int s;
    int i;
    int j;

    t = *m;
    c = sub_48A0F0(angle);
    s = sub_48A110(angle);
    for (j = 0; j < 3; j++) {
        m->m[0][j] = (c * t.m[0][j] + s * t.m[2][j]) >> 12;
    }
    *(int*)&m->m[1][0] = *(int*)&t.m[1][0];
    m->m[1][2] = t.m[1][2];
    for (i = 0; i < 3; i++) {
        m->m[2][i] = (c * t.m[2][i] - s * t.m[0][i]) >> 12;
    }
    return m;
}

PsxMatrix* sub_489DC0(int angle, PsxMatrix* m)
{
    PsxMatrix t;
    int c;
    int s;
    int j;

    t = *m;
    c = sub_48A0F0(angle);
    s = sub_48A110(angle);
    for (j = 0; j < 3; j++) {
        m->m[0][j] = (t.m[0][j] * c - t.m[1][j] * s) >> 12;
    }
    for (j = 0; j < 3; j++) {
        m->m[1][j] = (t.m[0][j] * s + t.m[1][j] * c) >> 12;
    }
    *(int*)&m->m[2][0] = *(int*)&t.m[2][0];
    m->m[2][2] = t.m[2][2];
    return m;
}

PsxMatrix* sub_489E70(PsxMatrix* m, PsxVector* v)
{
    m->t[0] = v->vx;
    m->t[1] = v->vy;
    m->t[2] = v->vz;
    return m;
}

PsxMatrix* sub_489E90(PsxMatrix* m0, PsxMatrix* m1)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m1->m[i][j] = m0->m[j][i];
        }
    }
    return m1;
}

void sub_489ED0(PsxMatrix* m)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            win32_geometry_matrix.m[i][j] = m->m[i][j];
        }
    }
}

void sub_489F00(PsxMatrix* m)
{
    int i;

    for (i = 0; i < 3; i++) {
        win32_geometry_matrix.t[i] = m->t[i];
    }
}

extern int win32_matrix_stack_depth;
extern PsxMatrix win32_matrix_stack[];
extern int win32_geometry_offset_x;
extern int win32_geometry_offset_y;
extern int win32_projection_distance;
extern int win32_cosine_table[];
extern int win32_sine_table[];

void sub_489F20(void)
{
    PsxMatrix* p;

    p = &win32_matrix_stack[win32_matrix_stack_depth];
    *p = win32_geometry_matrix;
    win32_matrix_stack_depth++;
}

void sub_489F50(void)
{
    win32_matrix_stack_depth--;
    win32_geometry_matrix = win32_matrix_stack[win32_matrix_stack_depth];
}

void sub_489F80(int x, int y)
{
    win32_geometry_offset_x = x;
    win32_geometry_offset_y = y;
}

void sub_489FA0(int h)
{
    win32_projection_distance = h;
}

void sub_48A030(PsxSVector* v, PsxVector* r, int* flag);

int sub_489FB0(PsxSVector* v, int* sxy, int* p, int* flag)
{
    PsxVector r;
    int z;

    sub_48A030(v, &r, flag);
    z = r.vz;
    if (z == 0) {
        z = 1;
    }
    *sxy = ((r.vx * win32_projection_distance / z + win32_geometry_offset_x) & 0xFFFF) | ((r.vy * win32_projection_distance / z + win32_geometry_offset_y) << 16);
    return z >> 2;
}

void sub_48A030(PsxSVector* v, PsxVector* r, int* flag)
{
    sub_489A60(&win32_geometry_matrix, v, r);
    r->vx += win32_geometry_matrix.t[0];
    r->vy += win32_geometry_matrix.t[1];
    r->vz += win32_geometry_matrix.t[2];
}

int sub_48A080(PsxSVector* v0, PsxSVector* v1, PsxSVector* v2, PsxSVector* v3, int* sxy0,
    int* sxy1, int* sxy2, int* sxy3, int* p, int* flag)
{
    int z;

    z = sub_489FB0(v0, sxy0, p, flag);
    z += sub_489FB0(v1, sxy1, p, flag);
    z += sub_489FB0(v2, sxy2, p, flag);
    z += sub_489FB0(v3, sxy3, p, flag);
    return z >> 2;
}

int sub_48A0F0(int angle)
{
    return win32_cosine_table[angle & 0xFFF];
}

int sub_48A110(int angle)
{
    return win32_sine_table[angle & 0xFFF];
}

extern unsigned long* win32_display_buffer;
extern unsigned char win32_row_buffer[];

void sub_48A130(int a0, int a1, int a2, int a3, int a4)
{
    __asm {
        mov edi, a0
        mov esi, a1
        mov eax, a2
        mov edx, a3
        mov ebx, a4
        mov ebp, [win32_display_buffer]
        test eax, 1
        jne L48A25D
        add esi, 0x280
        add edi, 0x140
        mov ecx, 0x78
L48A167:
        push ecx
        push edx
        mov ecx, 0xffffffb0
        mov eax, [esi+ecx*8]
        mov ebx, eax
        shr eax, 0x10
        and ebx, 0xffff
L48A17C:
        mov eax, [ebp+eax*4]
        mov ebx, [ebp+ebx*4]
        and eax, 0xff00
        and ebx, 0xff
        mov edx, [esi+ecx*8+4]
        or eax, ebx
        mov ebx, edx
        and edx, 0xffff
        shr ebx, 0x10
        mov edx, [ebp+edx*4]
        mov ebx, [ebp+ebx*4]
        and edx, 0xff0000
        and ebx, 0xff000000
        or edx, eax
        mov eax, [esi+ecx*8+8]
        or edx, ebx
        mov ebx, eax
        mov [edi+ecx*4], edx
        shr eax, 0x10
        and ebx, 0xffff
        inc ecx
        jne L48A17C
        pop edx
        add edi, edx
        add esi, 0x800
        push edx
        mov ecx, 0xffffffb0
        mov eax, [esi+ecx*8]
        mov ebx, eax
        shr eax, 0x10
        and ebx, 0xffff
L48A1EA:
        mov ebx, [ebp+ebx*4]
        mov eax, [ebp+eax*4]
        shr ebx, 8
        and eax, 0xff
        shl eax, 8
        and ebx, 0xff
        mov edx, [esi+ecx*8+4]
        or eax, ebx
        mov ebx, edx
        and edx, 0xffff
        shr ebx, 0x10
        mov edx, [ebp+edx*4]
        mov ebx, [ebp+ebx*4]
        and edx, 0xff000000
        shr edx, 8
        and ebx, 0xff0000
        shl ebx, 8
        or edx, eax
        mov eax, [esi+ecx*8+8]
        or edx, ebx
        mov ebx, eax
        mov [edi+ecx*4], edx
        shr eax, 0x10
        and ebx, 0xffff
        inc ecx
        jne L48A1EA
        pop edx
        pop ecx
        add edi, edx
        add esi, 0x800
        dec ecx
        jne L48A167
        jmp L48A384
L48A25D:
        test ebx, 1
        jne L48A327
        lea ebx, [win32_row_buffer]
        and ebx, 0xffffffe0
        add ebx, 0x20
        mov eax, edi
        add eax, 0x10
        and eax, 0x1c
        add ebx, eax
        add ebx, 0x280
        add esi, 0x280
        add edi, 0x280
        mov ecx, 0xf0
L48A296:
        push ecx
        push edx
        mov ecx, 0xffffff60
        mov edx, [esi+ecx*4]
        mov eax, edx
        shr edx, 0x10
        and eax, 0xffff
L48A2AA:
        mov eax, [ebp+eax*4]
        mov edx, [ebp+edx*4]
        and eax, 0xffff
        and edx, 0xffff0000
        nop
        or eax, edx
        mov edx, [esi+ecx*4+4]
        mov [edi+ecx*4], eax
        mov [ebx+ecx*4], eax
        mov eax, edx
        shr edx, 0x10
        and eax, 0xffff
        inc ecx
        jne L48A2AA
        pop edx
        add edi, edx
        push edx
        push esi
        mov ecx, 0xffffff60
        mov eax, [ebx+ecx*4]
        mov edx, eax
        and edx, 0xff00ff00
        and eax, 0xff00ff
L48A2F1:
        shr edx, 8
        mov esi, [ebx+ecx*4+4]
        shl eax, 8
        nop
        or edx, eax
        mov eax, esi
        mov [edi+ecx*4], edx
        mov edx, eax
        and eax, 0xff00ff
        and edx, 0xff00ff00
        inc ecx
        jne L48A2F1
        pop esi
        pop edx
        pop ecx
        add edi, edx
        add esi, 0x800
        dec ecx
        jne L48A296
        jmp L48A384
L48A327:
        add esi, 0x280
        add edi, 0x280
        add edx, edx
        mov ecx, 0xf0
L48A33A:
        push ecx
        push edx
        mov ecx, 0xffffff60
        mov edx, [esi+ecx*4]
        mov eax, edx
        shr edx, 0x10
        and eax, 0xffff
L48A34E:
        mov eax, [ebp+eax*4]
        mov edx, [ebp+edx*4]
        and eax, 0xffff
        and edx, 0xffff0000
        or eax, edx
        mov edx, [esi+ecx*4+4]
        mov [edi+ecx*4], eax
        mov eax, edx
        shr edx, 0x10
        and eax, 0xffff
        inc ecx
        jne L48A34E
        pop edx
        pop ecx
        add edi, edx
        add esi, 0x800
        dec ecx
        jne L48A33A
L48A384:
    }
}

void sub_48A390(int a0, int a1, int a2, int a3, int a4)
{
    __asm {
        mov edi, a0
        mov esi, a1
        mov eax, a2
        mov edx, a3
        mov ebx, a4
        mov ebp, [win32_display_buffer]
        test eax, 1
        jne L48A415
        add esi, 0x280
        add edi, 0x280
        mov ecx, 0xf0
L48A3C3:
        push ecx
        push edx
        mov ecx, 0xffffff60
        mov eax, [esi+ecx*4]
        mov ebx, eax
        shr eax, 0x10
        and ebx, 0xffff
L48A3D8:
        mov edx, [ebp+eax*4]
        mov ebx, [ebp+ebx*4]
        and edx, 0xffff0000
        and ebx, 0xffff
        mov eax, [esi+ecx*4+4]
        or edx, ebx
        mov ebx, eax
        mov [edi+ecx*4], edx
        shr eax, 0x10
        and ebx, 0xffff
        inc ecx
        jne L48A3D8
        pop edx
        pop ecx
        add edi, edx
        add esi, 0x800
        dec ecx
        jne L48A3C3
        jmp L48A506
L48A415:
        test ebx, 1
        jne L48A4B2
        lea ebx, [win32_row_buffer]
        and ebx, 0xffffffe0
        add ebx, 0x20
        mov eax, edi
        add eax, 0x10
        and eax, 0x1c
        add ebx, eax
        add ebx, 0x500
        add esi, 0x280
        add edi, 0x500
        mov ecx, 0xf0
L48A44E:
        push ecx
        push edx
        mov ecx, 0xffffff60
        mov edx, [esi+ecx*4]
        mov eax, edx
        shr edx, 0x10
        and eax, 0xffff
L48A462:
        mov eax, [ebp+eax*4]
        mov edx, [ebp+edx*4]
        mov [edi+ecx*8], eax
        mov [edi+ecx*8+4], edx
        mov [ebx+ecx*8], eax
        mov eax, [esi+ecx*4+4]
        mov [ebx+ecx*8+4], edx
        mov edx, eax
        shr edx, 0x10
        and eax, 0xffff
        inc ecx
        jne L48A462
        pop edx
        add edi, edx
        push edx
        mov ecx, 0xffffff60
L48A492:
        mov eax, [ebx+ecx*8]
        mov edx, [ebx+ecx*8+4]
        mov [edi+ecx*8], eax
        mov [edi+ecx*8+4], edx
        inc ecx
        jne L48A492
        pop edx
        pop ecx
        add edi, edx
        add esi, 0x800
        dec ecx
        jne L48A44E
        jmp L48A506
L48A4B2:
        add esi, 0x280
        add edi, 0x500
        add edx, edx
        mov ecx, 0xf0
L48A4C5:
        push ecx
        push edx
        mov ecx, 0xffffff60
        mov edx, [esi+ecx*4]
        mov eax, edx
        shr edx, 0x10
        and eax, 0xffff
L48A4D9:
        mov eax, [ebp+eax*4]
        mov edx, [ebp+edx*4]
        mov [edi+ecx*8], eax
        mov eax, [esi+ecx*4+4]
        mov [edi+ecx*8+4], edx
        mov edx, eax
        shr edx, 0x10
        and eax, 0xffff
        inc ecx
        jne L48A4D9
        pop edx
        pop ecx
        add edi, edx
        add esi, 0x800
        dec ecx
        jne L48A4C5
L48A506:
    }
}

void sub_48A510(int a0, int a1, int a2)
{
    __asm {
        mov edi, a1
        mov esi, a0
        sub edi, 0x20
        mov ebp, a2
        mov ecx, 0x10
        mov eax, [esi]
L48A529:
        add edi, 0x20
        mov edx, eax
        shr eax, 4
        mov ebx, edx
        and eax, 0xf
        and edx, 0xf
        mov eax, [ebp+eax*2]
        mov edx, [ebp+edx*2]
        shl eax, 0x10
        and edx, 0xffff
        shr ebx, 8
        or edx, eax
        mov eax, ebx
        mov [edi], edx
        shr ebx, 4
        mov edx, eax
        and ebx, 0xf
        and eax, 0xf
        mov ebx, [ebp+ebx*2]
        mov eax, [ebp+eax*2]
        shl ebx, 0x10
        and eax, 0xffff
        shr edx, 8
        or eax, ebx
        mov ebx, edx
        mov [edi+4], eax
        shr edx, 4
        mov eax, ebx
        and edx, 0xf
        and ebx, 0xf
        mov edx, [ebp+edx*2]
        mov ebx, [ebp+ebx*2]
        shl edx, 0x10
        and ebx, 0xffff
        shr eax, 8
        or ebx, edx
        mov edx, eax
        mov [edi+8], ebx
        shr eax, 4
        and edx, 0xf
        mov eax, [ebp+eax*2]
        mov edx, [ebp+edx*2]
        shl eax, 0x10
        and edx, 0xffff
        mov ebx, [esi+4]
        or edx, eax
        mov eax, ebx
        mov [edi+0xc], edx
        shr ebx, 4
        mov edx, eax
        and ebx, 0xf
        and eax, 0xf
        mov ebx, [ebp+ebx*2]
        mov eax, [ebp+eax*2]
        shl ebx, 0x10
        and eax, 0xffff
        shr edx, 8
        or eax, ebx
        mov ebx, edx
        mov [edi+0x10], eax
        shr edx, 4
        mov eax, ebx
        and edx, 0xf
        and ebx, 0xf
        mov edx, [ebp+edx*2]
        mov ebx, [ebp+ebx*2]
        shl edx, 0x10
        and ebx, 0xffff
        shr eax, 8
        or ebx, edx
        mov edx, eax
        mov [edi+0x14], ebx
        shr eax, 4
        mov ebx, edx
        and eax, 0xf
        and edx, 0xf
        mov eax, [ebp+eax*2]
        mov edx, [ebp+edx*2]
        shl eax, 0x10
        and edx, 0xffff
        shr ebx, 8
        or edx, eax
        mov eax, ebx
        mov [edi+0x18], edx
        shr ebx, 4
        and eax, 0xf
        mov ebx, [ebp+ebx*2]
        mov eax, [ebp+eax*2]
        shl ebx, 0x10
        and eax, 0xffff
        add esi, 0x800
        or eax, ebx
        dec ecx
        mov [edi+0x1c], eax
        mov eax, [esi]
        jne L48A529
    }
}

void sub_48A660(int a0, int a1, int a2, int a3)
{
    __asm {
        mov edi, a0
        mov esi, a1
        mov ecx, a3
        mov ebp, a2
        test ebp, 1
        je L48A6A8
        lea esi, [esi+ebp*2]
        lea edi, [edi+ebp*2]
        not ebp
        add ebp, 1
        xor eax, eax
L48A687:
        mov ebx, ebp
L48A689:
        mov eax, [esi+ebx*2]
        test eax, 0xffff
        je L48A697
        mov [edi+ebx*2], ax
L48A697:
        inc ebx
        jne L48A689
        add edi, 0x800
        add esi, 0x20
        dec ecx
        jne L48A687
        jmp L48A6F9
L48A6A8:
        shr ebp, 1
        lea esi, [esi+ebp*4]
        lea edi, [edi+ebp*4]
        not ebp
        add ebp, 1
        mov edx, ecx
L48A6B7:
        mov ecx, ebp
L48A6B9:
        mov eax, [esi+ecx*4]
        test eax, 0xffff0000
        je L48A6DF
        test eax, 0xffff
        je L48A6D2
        mov [edi+ecx*4], eax
        inc ecx
        jne L48A6B9
        jmp L48A6ED
L48A6D2:
        shr eax, 0x10
        mov [edi+ecx*4+2], ax
        inc ecx
        jne L48A6B9
        jmp L48A6ED
L48A6DF:
        test eax, 0xffff
        je L48A6EA
        mov [edi+ecx*4], ax
L48A6EA:
        inc ecx
        jne L48A6B9
L48A6ED:
        add edi, 0x800
        add esi, 0x20
        dec edx
        jne L48A6B7
L48A6F9:
    }
}

void sub_48A700(int a0, int a1, int a2, int a3)
{
    __asm {
        mov edi, a0
        mov esi, a1
        mov ecx, a3
        mov ebp, a2
        lea esi, [esi+ebp*2]
        lea edi, [edi+ebp*2]
        not ebp
        add ebp, 1
L48A71D:
        push ecx
        mov ecx, ebp
L48A720:
        mov eax, [esi+ecx*2]
        and eax, 0xffff
        je L48A75B
        test eax, 0x8000
        je L48A757
        mov ebx, [edi+ecx*2]
        and eax, 0x7bdf
        and ebx, 0x7bdf
        mov edx, 0x8420
        add ebx, eax
        and edx, ebx
        mov eax, edx
        shr edx, 5
        and ebx, 0x7bdf
        sub eax, edx
        or eax, ebx
L48A757:
        mov [edi+ecx*2], ax
L48A75B:
        inc ecx
        jne L48A720
        add edi, 0x800
        add esi, 0x20
        pop ecx
        dec ecx
        jne L48A71D
    }
}
