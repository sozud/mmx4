#include <windows.h>
#include <ddraw.h>
#include <string.h>

extern "C" {
IDirectDrawSurface* DDLoadBitmap(IDirectDraw* pdd, LPCSTR szBitmap, int dx, int dy);
HRESULT DDReLoadBitmap(IDirectDrawSurface* pdds, LPCSTR szBitmap);
HRESULT DDCopyBitmap(IDirectDrawSurface* pdds, HBITMAP hbm, int x, int y, int dx, int dy);
IDirectDrawPalette* DDLoadPalette(IDirectDraw* pdd, LPCSTR szBitmap);
DWORD DDColorMatch(IDirectDrawSurface* pdds, COLORREF rgb);
HRESULT DDSetColorKey(IDirectDrawSurface* pdds, COLORREF rgb);
void palette_convert(PALETTEENTRY* sys, PALETTEENTRY* pal);
}

IDirectDrawSurface* DDLoadBitmap(IDirectDraw* pdd, LPCSTR szBitmap, int dx, int dy)
{
    DDSURFACEDESC ddsd;
    BITMAP bm;
    HBITMAP hbm;
    IDirectDrawSurface* pdds;

    hbm = (HBITMAP)LoadImageA(GetModuleHandleA(NULL), szBitmap, IMAGE_BITMAP, dx, dy, LR_CREATEDIBSECTION);
    if (hbm == NULL) {
        hbm = (HBITMAP)LoadImageA(NULL, szBitmap, IMAGE_BITMAP, dx, dy, LR_LOADFROMFILE | LR_CREATEDIBSECTION);
    }
    if (hbm == NULL) {
        return NULL;
    }
    GetObjectA(hbm, sizeof(bm), &bm);
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
    ddsd.dwWidth = bm.bmWidth;
    ddsd.dwHeight = bm.bmHeight;
    if (pdd->CreateSurface(&ddsd, &pdds, NULL) != DD_OK) {
        return NULL;
    }
    DDCopyBitmap(pdds, hbm, 0, 0, 0, 0);
    DeleteObject(hbm);
    return pdds;
}

HRESULT DDReLoadBitmap(IDirectDrawSurface* pdds, LPCSTR szBitmap)
{
    HRESULT hr;
    HBITMAP hbm;

    hbm = (HBITMAP)LoadImageA(GetModuleHandleA(NULL), szBitmap, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
    if (hbm == NULL) {
        hbm = (HBITMAP)LoadImageA(NULL, szBitmap, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION);
    }
    if (hbm == NULL) {
        OutputDebugStringA("handle is null\n");
        return E_FAIL;
    }
    hr = DDCopyBitmap(pdds, hbm, 0, 0, 0, 0);
    if (hr != DD_OK) {
        OutputDebugStringA("ddcopybitmap failed\n");
    }
    DeleteObject(hbm);
    return hr;
}

HRESULT DDCopyBitmap(IDirectDrawSurface* pdds, HBITMAP hbm, int x, int y, int dx, int dy)
{
    HDC hdcImage;
    DDSURFACEDESC ddsd;
    HRESULT hr;
    HDC hdc;
    BITMAP bm;

    if (hbm == NULL || pdds == NULL) {
        return E_FAIL;
    }
    pdds->Restore();
    hdcImage = CreateCompatibleDC(NULL);
    if (!hdcImage) {
        OutputDebugStringA("createcompatible dc failed\n");
    }
    SelectObject(hdcImage, hbm);
    GetObjectA(hbm, sizeof(bm), &bm);
    dx = dx == 0 ? bm.bmWidth : dx;
    dy = dy == 0 ? bm.bmHeight : dy;
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = DDSD_HEIGHT | DDSD_WIDTH;
    pdds->GetSurfaceDesc(&ddsd);
    if ((hr = pdds->GetDC(&hdc)) == DD_OK) {
        StretchBlt(hdc, 0, 0, ddsd.dwWidth, ddsd.dwHeight, hdcImage, x, y, dx, dy, SRCCOPY);
        pdds->ReleaseDC(hdc);
    }
    DeleteDC(hdcImage);
    return hr;
}

IDirectDrawPalette* DDLoadPalette(IDirectDraw* pdd, LPCSTR szBitmap)
{
    RGBQUAD* prgb;
    int i9;
    int k1;
    int j9;
    int fh_;
    int g[8];
    IDirectDrawPalette* ddpal;
    HRSRC h;
    int ci;
    PALETTEENTRY pal[256];
    int n;
    int b0[5];
    LPBITMAPINFOHEADER lpbi0;
    PALETTEENTRY ape9[256];
    int count8;
    int r0[7];

    n = 10;
    r0[0] = 0;
    r0[1] = 1;
    r0[2] = 2;
    r0[3] = 3;
    r0[4] = 5;
    r0[5] = 7;
    r0[6] = 9;
    g[0] = 0;
    g[1] = 1;
    g[2] = 2;
    g[3] = 3;
    g[4] = 5;
    g[5] = 7;
    g[6] = 9;
    g[7] = 11;
    b0[0] = 0;
    b0[1] = 1;
    b0[2] = 2;
    b0[3] = 4;
    b0[4] = 6;
    for (i9 = 0; i9 < 6; i9++) {
        for (j9 = 0; j9 < 8; j9++) {
            for (k1 = 0; k1 < 5 && n < 246; k1++) {
                if ((i9 == 0 && j9 == 0 && k1 == 0) || (i9 == 0 && j9 == 0 && k1 == 4)
                    || (i9 == 0 && j9 == 7 && k1 == 0) || (i9 == 0 && j9 == 7 && k1 == 4)
                    || (i9 == 5 && j9 == 0 && k1 == 0) || (i9 == 5 && j9 == 0 && k1 == 4)
                    || (i9 == 5 && j9 == 7 && k1 == 0) || (i9 == 5 && j9 == 7 && k1 == 4)) {
                    continue;
                }
                ape9[n].peRed = r0[i9] * 255 / 9;
                ape9[n].peGreen = g[j9] * 255 / 11;
                ape9[n].peBlue = b0[k1] * 255 / 6;
                ape9[n++].peFlags = 0;
            }
        }
    }
    for (ci = 1; ci < 11 && n < 246; ci++) {
        ape9[n].peRed = ci * 255 / 11;
        ape9[n].peGreen = ci * 255 / 11;
        ape9[n].peBlue = ci * 255 / 11;
        ape9[n++].peFlags = 0;
    }
    if (szBitmap && (h = FindResourceA(NULL, szBitmap, RT_BITMAP))) {
        lpbi0 = (LPBITMAPINFOHEADER)LockResource(LoadResource(NULL, h));
        if (!lpbi0) {
            OutputDebugStringA("lock resource failed\n");
        }
        prgb = (RGBQUAD*)((BYTE*)lpbi0 + lpbi0->biSize);
        if (lpbi0 == NULL || lpbi0->biSize < sizeof(BITMAPINFOHEADER)) {
            count8 = 0;
        } else if (lpbi0->biBitCount > 8) {
            count8 = 0;
        } else if (lpbi0->biClrUsed == 0) {
            count8 = 1 << lpbi0->biBitCount;
        } else {
            count8 = lpbi0->biClrUsed;
        }
        for (ci = 0; ci < count8; ci++) {
            ape9[ci].peRed = prgb[ci].rgbRed;
            ape9[ci].peGreen = prgb[ci].rgbGreen;
            ape9[ci].peBlue = prgb[ci].rgbBlue;
            ape9[ci].peFlags = 0;
        }
    } else if (szBitmap && (fh_ = _lopen(szBitmap, OF_READ)) != -1) {
        BITMAPFILEHEADER bf;
        BITMAPINFOHEADER bi;

        _lread(fh_, &bf, sizeof(bf));
        _lread(fh_, &bi, sizeof(bi));
        _lread(fh_, ape9, sizeof(ape9));
        _lclose(fh_);
        if (bi.biSize != sizeof(BITMAPINFOHEADER)) {
            count8 = 0;
        } else if (bi.biBitCount > 8) {
            count8 = 0;
        } else if (bi.biClrUsed == 0) {
            count8 = 1 << bi.biBitCount;
        } else {
            count8 = bi.biClrUsed;
        }
        for (ci = 0; ci < count8; ci++) {
            BYTE r = ape9[ci].peRed;
            ape9[ci].peRed = ape9[ci].peBlue;
            ape9[ci].peBlue = r;
        }
    }
    palette_convert(pal, ape9);
    pdd->CreatePalette(DDPCAPS_8BIT, pal, &ddpal, NULL);
    return ddpal;
}

DWORD DDColorMatch(IDirectDrawSurface* pdds, COLORREF rgb)
{
    DDSURFACEDESC ddsd;
    HRESULT hres;
    HDC hdc;
    COLORREF rgbT;
    DWORD dw;

    rgbT = 0;
    dw = CLR_INVALID;
    if (rgb != CLR_INVALID && pdds->GetDC(&hdc) == DD_OK) {
        rgbT = GetPixel(hdc, 0, 0);
        SetPixel(hdc, 0, 0, rgb);
        pdds->ReleaseDC(hdc);
    }
    ddsd.dwSize = sizeof(ddsd);
    while ((hres = pdds->Lock(NULL, &ddsd, 0, NULL)) == DDERR_WASSTILLDRAWING) {
    }
    if (hres == DD_OK) {
        dw = *(DWORD*)ddsd.lpSurface;
        dw &= (1 << ddsd.ddpfPixelFormat.dwRGBBitCount) - 1;
        pdds->Unlock(NULL);
    }
    if (rgb != CLR_INVALID && pdds->GetDC(&hdc) == DD_OK) {
        SetPixel(hdc, 0, 0, rgbT);
        pdds->ReleaseDC(hdc);
    }
    return dw;
}

HRESULT DDSetColorKey(IDirectDrawSurface* pdds, COLORREF rgb)
{
    DDCOLORKEY ddck;

    ddck.dwColorSpaceLowValue = DDColorMatch(pdds, rgb);
    ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue;
    return pdds->SetColorKey(DDCKEY_SRCBLT, &ddck);
}

void palette_convert(PALETTEENTRY* sys, PALETTEENTRY* pal)
{
    int c1;
    int c0_;
    HDC hdcm;
    int nStatic6;
    int i9;
    int last;
    int c2;
    int c3;
    int adj2;

    nStatic6 = 10;
    hdcm = GetDC(0);
    if (GetDeviceCaps(hdcm, BITSPIXEL) > 8) {
        nStatic6 = 0;
    }
    last = 256 - nStatic6;
    if (nStatic6 > 0) {
        GetSystemPaletteEntries(hdcm, 0, nStatic6, sys);
        GetSystemPaletteEntries(hdcm, last, nStatic6, &sys[last]);
    }
    ReleaseDC(0, hdcm);
    for (i9 = 0; i9 < nStatic6; i9++) {
        pal[i9].peRed = sys[i9].peRed;
        pal[i9].peGreen = sys[i9].peGreen;
        pal[i9].peBlue = sys[i9].peBlue;
        sys[i9].peFlags = 0;
        pal[last + i9].peRed = sys[last + i9].peRed;
        pal[last + i9].peGreen = sys[last + i9].peGreen;
        pal[last + i9].peBlue = sys[last + i9].peBlue;
        sys[last + i9].peFlags = 0;
    }
    if (nStatic6 == 10) {
        c0_ = 0;
        c1 = 0;
        c2 = 0;
        c3 = 0;
        for (i9 = nStatic6; i9 < last; i9++) {
            if (memcmp(&pal[i9], &pal[8], 4) == 0) {
                adj2 = ++c0_;
            } else if (memcmp(&pal[i9], &pal[9], 4) == 0) {
                adj2 = ++c1;
            } else if (memcmp(&pal[i9], &pal[246], 4) == 0) {
                adj2 = ++c2;
            } else if (memcmp(&pal[i9], &pal[247], 4) == 0) {
                adj2 = ++c3;
            } else {
                continue;
            }
            if (pal[i9].peBlue - adj2 < 0) {
                pal[i9].peBlue = pal[i9].peBlue + adj2;
            } else {
                pal[i9].peBlue = pal[i9].peBlue - adj2;
            }
        }
    }
    for (i9 = nStatic6; i9 < last; i9++) {
        sys[i9].peRed = pal[i9].peRed;
        sys[i9].peGreen = pal[i9].peGreen;
        sys[i9].peBlue = pal[i9].peBlue;
        sys[i9].peFlags = PC_NOCOLLAPSE;
    }
}
