#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <string.h>

struct SoundStream {
    WAVEFORMATEX* pwfx;
    HMMIO hmmio;
    MMCKINFO ckIn;
    MMCKINFO ckInRiff;
    LPDIRECTSOUNDBUFFER buffer;
    DWORD size;
    DWORD write;
    DWORD progress;
    DWORD silence;
    int finished;
    int loop;
    int done;
};

extern "C" {
int WaveOpenFile(char* pszFileName, HMMIO* phmmioIn, WAVEFORMATEX** ppwfxInfo, MMCKINFO* pckInRIFF);
int WaveStartDataRead(HMMIO* phmmioIn, MMCKINFO* pckIn, MMCKINFO* pckInRIFF);
int WaveReadFile(HMMIO hmmioIn, UINT cbRead, BYTE* pbDest, MMCKINFO* pckIn, UINT* cbActualRead);
int WaveCloseReadFile(HMMIO* phmmio, WAVEFORMATEX** ppwfxSrc);

int stream_open(LPDIRECTSOUND ds, SoundStream* s, char* name);
void stream_fill(SoundStream* s);
void stream_update(SoundStream* s);
}

int stream_open(LPDIRECTSOUND ds, SoundStream* s, char* name)
{
    DWORD rem;
    LPDIRECTSOUNDBUFFER buf;
    int err;
    DSBUFFERDESC desc;
    HRESULT hr1;
    int ret;

    buf = 0;
    if ((err = WaveOpenFile(name, &s->hmmio, &s->pwfx, &s->ckInRiff)) != 0) {
        return -100;
    }
    if (s->pwfx->wFormatTag != WAVE_FORMAT_PCM) {
        ret = -101;
        goto fail;
    }
    if ((err = WaveStartDataRead(&s->hmmio, &s->ckIn, &s->ckInRiff)) != 0) {
        ret = -103;
        goto fail;
    }
    s->size = s->pwfx->nSamplesPerSec * 3 * s->pwfx->nBlockAlign;
    s->size /= 4;
    rem = s->size % s->pwfx->nBlockAlign;
    if (rem != 0) {
        s->size += s->pwfx->nBlockAlign - rem;
    }
    s->size *= 4;
    if (s->size > s->ckIn.cksize) {
        s->size = s->ckIn.cksize;
    }
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_CTRLDEFAULT | 0x10000;
    desc.dwBufferBytes = s->size;
    desc.lpwfxFormat = s->pwfx;
    if ((hr1 = ds->CreateSoundBuffer(&desc, &buf, 0)) != DS_OK) {
        ret = -102;
        goto fail;
    }
    s->buffer = buf;
    s->done = 0;
    s->silence = 0;
    stream_fill(s);
    s->finished = 0;
    return 0;

fail:
    WaveCloseReadFile(&s->hmmio, &s->pwfx);
    return ret;
}

void stream_fill(SoundStream* s)
{
    HRESULT hr;
    UINT read;
    BYTE* ptr28;
    int err8;
    DWORD len1;
    BYTE* ptr1;
    DWORD len2;
    UINT remain7;
    BYTE* p8;
    LPDIRECTSOUNDBUFFER bufn;

    bufn = s->buffer;
    if ((hr = bufn->Lock(0, s->size, (void**)&ptr1, &len1, (void**)&ptr28, &len2, 0)) != DS_OK) {
        return;
    }
    if (len1 != 0) {
        if ((err8 = WaveReadFile(s->hmmio, len1, ptr1, &s->ckIn, &read)) != 0) {
        } else if (read < len1) {
            if (s->loop != 0) {
                p8 = ptr1;
                remain7 = len1;
                do {
                    p8 += read;
                    remain7 -= read;
                    if ((err8 = WaveStartDataRead(&s->hmmio, &s->ckIn, &s->ckInRiff)) != 0) {
                        break;
                    }
                    if ((err8 = WaveReadFile(s->hmmio, remain7, p8, &s->ckIn, &read)) != 0) {
                        break;
                    }
                } while (read < remain7);
            } else {
                s->done = 1;
                s->silence = read;
                memset(ptr1 + read, (BYTE)(s->pwfx->wBitsPerSample == 8 ? 128 : 0), len1 - read);
            }
        }
    }
    hr = bufn->Unlock(ptr1, len1, ptr28, 0);
    s->progress = 0;
    s->write = 0;
}

void stream_update(SoundStream* s)
{
    int restored;
    UINT read;
    DWORD len1_;
    BYTE* p2;
    DWORD played;
    UINT read2;
    BYTE* ptr26;
    DWORD towrite2;
    int err6;
    UINT read19;
    DWORD status3;
    HRESULT hr9;
    DWORD writepos;
    BYTE* ptr1;
    DWORD len2;
    DWORD play1;
    UINT remain7;
    LPDIRECTSOUNDBUFFER bufn;

    restored = 0;
    bufn = s->buffer;
    if (bufn == 0) {
        return;
    }
    bufn->GetStatus(&status3);
    if (status3 & DSBSTATUS_BUFFERLOST) {
        if ((hr9 = bufn->Restore()) < 0) {
            return;
        }
        s->write = 0;
        restored = 1;
    }
    bufn->GetCurrentPosition(&play1, &writepos);
    if (play1 == s->write && restored == 0) {
        return;
    }
    if (s->done != 0 && s->silence == 0) {
        if (s->finished == 0) {
            s->finished = 1;
        }
        return;
    }
    if (play1 < s->write) {
        played = play1 + s->size - s->write;
    } else {
        played = play1 - s->write;
    }
    if (restored != 0) {
        towrite2 = s->size * 2 / 4;
    } else {
        towrite2 = played;
    }
    s->progress += played;
    if (s->done != 0 && s->silence != 0) {
        if (towrite2 > s->silence) {
            s->silence = 0;
        } else {
            s->silence -= towrite2;
        }
        if (bufn->Lock(s->write, towrite2, (void**)&ptr1, &len1_, (void**)&ptr26, &len2, 0) != DS_OK) {
            return;
        }
        memset(ptr1, s->pwfx->wBitsPerSample == 8 ? 128 : 0, len1_);
        if (ptr26 != 0 && len2 != 0) {
            memset(ptr26, s->pwfx->wBitsPerSample == 8 ? 128 : 0, len2);
        }
        bufn->Unlock(ptr1, len1_, ptr26, len2);
        s->write += towrite2;
        if (s->write >= s->size) {
            s->write -= s->size;
        }
        return;
    }
    read19 = 0;
    read2 = 0;
    if (bufn->Lock(s->write, towrite2, (void**)&ptr1, &len1_, (void**)&ptr26, &len2, 0) != DS_OK) {
        return;
    }
    if (len1_ != 0 && s->finished == 0) {
        err6 = WaveReadFile(s->hmmio, len1_, ptr1, &s->ckIn, &read);
        read19 = read;
        if (read < len1_) {
            if (s->loop == 0) {
                memset(ptr1 + read, s->pwfx->wBitsPerSample == 8 ? 128 : 0, len1_ - read);
                s->done = 1;
                if (play1 > s->write) {
                    s->silence = s->write + s->size - play1 + read19;
                } else {
                    s->silence = s->write - play1 + read19;
                }
            } else {
                p2 = ptr1;
                remain7 = len1_;
                do {
                    p2 += read;
                    remain7 -= read;
                    if ((err6 = WaveStartDataRead(&s->hmmio, &s->ckIn, &s->ckInRiff)) != 0) {
                        break;
                    }
                    if ((err6 = WaveReadFile(s->hmmio, remain7, p2, &s->ckIn, &read)) != 0) {
                        break;
                    }
                } while (read < remain7);
            }
        }
    } else if (len1_ != 0 && s->finished != 0) {
        memset(ptr1, s->pwfx->wBitsPerSample == 8 ? 128 : 0, len1_);
    }
    if (len2 != 0 && s->finished == 0) {
        err6 = WaveReadFile(s->hmmio, len2, ptr26, &s->ckIn, &read);
        read2 = read;
        if (read < len2) {
            if (s->loop == 0) {
                memset(ptr26 + read, s->pwfx->wBitsPerSample == 8 ? 128 : 0, len2 - read);
                s->done = 1;
                if (play1 > s->write) {
                    s->silence = s->write + s->size - play1 + read19 + read2;
                } else {
                    s->silence = s->write - play1 + read19 + read2;
                }
            } else {
                p2 = ptr26;
                remain7 = len2;
                do {
                    p2 += read;
                    remain7 -= read;
                    if ((err6 = WaveStartDataRead(&s->hmmio, &s->ckIn, &s->ckInRiff)) != 0) {
                        break;
                    }
                    if ((err6 = WaveReadFile(s->hmmio, remain7, p2, &s->ckIn, &read)) != 0) {
                        break;
                    }
                } while (read < remain7);
            }
        }
    } else if (ptr26 != 0 && len2 != 0 && s->finished != 0) {
        memset(ptr26, s->pwfx->wBitsPerSample == 8 ? 128 : 0, len2);
    }
    bufn->Unlock(ptr1, len1_, ptr26, len2);
    s->write += towrite2;
    if (s->write >= s->size) {
        s->write -= s->size;
    }
    if (restored != 0) {
        bufn->Play(0, 0, DSBPLAY_LOOPING);
    }
}
