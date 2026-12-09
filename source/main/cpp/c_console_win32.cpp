#include "ccore/c_target.h"
#ifdef TARGET_PC

// Windows includes first
#    define WIN32_LEAN_AND_MEAN
#    define NOGDI
#    define NOMB
#    define NOKANJI
#    include <windows.h>
#    include <time.h>
#    include <stdio.h>

#    include "cbase/c_console.h"
#    include "cbase/c_printf.h"
#    include "cbase/c_runes.h"
#    include "cbase/c_va_list.h"

namespace ncore
{

    class out_writer_t : public iwriter_t
    {
    public:
        inline out_writer_t() {}

        virtual s32 vwrite(uchar32 c)
        {
            utf32::rune str[2] = {c, 0};
            return write_utf32(str, 0, 1);
        }

        virtual s32 vwrite(const char* str)
        {
            const s32 maxlen = 124;
            uchar16   str16[maxlen + 4];

            s32           l   = 0;
            ascii::pcrune src = str;
            while (*src != '\0')
            {
                uchar16* dst16 = (uchar16*)str16;
                uchar16* end16 = dst16 + maxlen;
                s32      ll    = 0;
                while (*src != '\0' && dst16 < end16)
                {
                    uchar32 c = *src++;
                    write_utf16(c, dst16, end16);
                    ll += 1;
                }
                str16[ll] = 0;
                ::OutputDebugStringW((LPCWSTR)str16);
                ::fputws((const wchar_t*)str16, stdout);
                l += ll;
            }
            return l;
        }

        virtual s32 vwrite(const char* str, const char* end)
        {
            return write_ascii(str, 0, (u32)(end - str));
        }

        virtual s32 vwrite(str_t const& str)
        {
            switch (str.m_type)
            {
                case ascii::TYPE: return write_ascii(str.m_ascii, str.m_str, str.m_end);
                case ucs2::TYPE: return write_utf16(str.m_ucs2, str.m_str, str.m_end);
                case utf16::TYPE: return write_utf16(str.m_utf16, str.m_str, str.m_end);
                case utf32::TYPE: return write_utf32(str.m_utf32, str.m_str, str.m_end);
                default:  //@todo: UTF-8
                    break;
            }
            return 0;
        }

        virtual void vflush() {}

        static void write_utf16(uchar32 rune, uchar16*& dest, uchar16 const* end)
        {
            s32 len = 0;
            if (rune < 0xd800)
            {
                len = 1;
            }
            else if (rune < 0xe000)
            {
                len = 0;
            }
            else if (rune < 0x010000)
            {
                len = 1;
            }
            else if (rune < 0x110000)
            {
                len = 2;
            }

            if (dest != nullptr && len > 0)
            {
                if (len == 1 && dest < end)
                {
                    *dest++ = (uchar16)rune;
                }
                else if ((dest + 1) < end)
                {
                    // 20-bit intermediate value
                    u32 const iv = rune - 0x10000;
                    *dest++      = static_cast<uchar16>((iv >> 10) + 0xd800);
                    *dest++      = static_cast<uchar16>((iv & 0x03ff) + 0xdc00);
                }
            }
        }

        static s32 write_ascii(const char* str, u32 str_start, u32 str_end)
        {
            const s32 maxlen = 124;
            uchar16   str16[maxlen + 4];

            s32           l   = 0;
            ascii::pcrune src = str;
            ascii::pcrune end = str + str_end;
            while (src < end)
            {
                uchar16* dst16 = (uchar16*)str16;
                uchar16* end16 = dst16 + maxlen;
                s32      ll    = 0;
                while (src < end && dst16 < end16)
                {
                    uchar32 c = *src++;
                    write_utf16(c, dst16, end16);
                    ll += 1;
                }
                str16[ll] = 0;
                ::OutputDebugStringW((LPCWSTR)str16);
                ::fputws((const wchar_t*)str16, stdout);
                l += ll;
            }
            return l;
        }

        static s32 write_utf16(const utf16::pcrune str, u32 str_start, u32 str_end)
        {
            const s32 maxlen = 124;
            uchar16   str16[maxlen + 4];

            s32           l   = 0;
            utf16::pcrune src = str + str_start;
            utf16::pcrune end = str + str_end;
            while (src < end)
            {
                uchar16* dst16 = (uchar16*)str16;
                uchar16* end16 = dst16 + maxlen;
                s32      ll    = 0;
                while (src < end && dst16 < end16)
                {
                    utf16::rune c = *src++;
                    write_utf16(c, dst16, end16);
                    ll += 1;
                }
                str16[ll] = 0;
                ::OutputDebugStringW((LPCWSTR)str16);
                ::fputws((const wchar_t*)str16, stdout);
                l += ll;
            }
            return l;
        }

        static s32 write_utf32(const utf32::pcrune str, u32 str_start, u32 str_end)
        {
            const s32 maxlen = 124;
            uchar16   str16[maxlen + 4];

            s32           l   = 0;
            utf32::pcrune src = str + str_start;
            utf32::pcrune end = str + str_end;
            while (src < end)
            {
                uchar16* dst16 = (uchar16*)str16;
                uchar16* end16 = dst16 + maxlen;
                s32      ll    = 0;
                while (src < end && dst16 < end16)
                {
                    utf32::rune c = *src++;
                    write_utf16(c, dst16, end16);
                    ll += 1;
                }
                str16[ll] = 0;
                ::OutputDebugStringW((LPCWSTR)str16);
                ::fputws((const wchar_t*)str16, stdout);
                l += ll;
            }
            return l;
        }
    };

    class console_out_win32 : public console_t::out_t
    {
    public:
        virtual s32 color(console_t::EColor color) { return 0; }

        virtual void writeln()
        {
            ascii::rune line[] = {'\r', 0};
            out_writer_t::write_ascii(line,0,1);
        }

        virtual s32 write(const str_t& str)
        {
            switch (str.m_type)
            {
                case ascii::TYPE: return out_writer_t::write_ascii(str.m_ascii, str.m_str, str.m_end);
                case ucs2::TYPE: return out_writer_t::write_utf16(str.m_ucs2, str.m_str, str.m_end);
                case utf16::TYPE: return out_writer_t::write_utf16(str.m_utf16, str.m_str, str.m_end);
                case utf32::TYPE: return out_writer_t::write_utf32(str.m_utf32, str.m_str, str.m_end);
                default:  //@todo: UTF-8
                    break;
            }
            return 0;
        }

        virtual s32 write(const str_t& str, const va_t* argv, s32 argc)
        {
            out_writer_t dstwriter;
            vzprintf(&dstwriter, str, argv, argc);
            return 0;
        }
    };

    console_t::out_t* gGetDefaultConsoleOut()
    {
        static console_out_win32 sConsoleOut;
        return &sConsoleOut;
    }

};  // namespace ncore

#endif
