/* The character of a key typed into the password of loc_2AB90 (EINSTEIN, the
 * door of the lab), for both releases (instruction_replacements.sci, loc_2AC7B).
 *
 * The English release looks the key's scancode up in [loc_40EB4]: digits and
 * Latin letters, the character is 0x30 + the index.  The Russian translators
 * put a table of their own (digits and the 32 letters of the Russian layout,
 * ЙЦУКЕН) in the code, at 0x2A148, and found it from the return address on the
 * stack: [ebp+0x10] (0x1256E, the call of loc_12569) + 0x17BDA.  In the port the
 * return address is the host's address of loc_1256E, and the code is not in its
 * memory, so the keys read another table: a few gave wrong letters, the rest
 * none.  Their table is here; the release is told by its password, ЭЙНШТЕЙН
 * in code page 866 (Э = 0x9D) or EINSTEIN, at [loc_42604]. */

#include <stdint.h>

/* global_aliases.sci */
extern "C" uint8_t cyb_password[8];
extern "C" uint8_t cyb_password_keys[43];

/* CYB.EXE of the Russian release, 0x2A148: index 0-9 the digits (0x30 +
 * the index), 16-47 А-Я (0x70 + the index, code page 866) */
static const uint8_t russian_keys[48] = {
    0x0b, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0x21, 0x33, 0x20, 0x16, 0x26, 0x14, 0x27, 0x19, 0x30, 0x10, 0x13, 0x25, 0x2f, 0x15, 0x24, 0x22,
    0x23, 0x2e, 0x31, 0x12, 0x1e, 0x1a, 0x11, 0x2d, 0x17, 0x18, 0x1b, 0x1f, 0x32, 0x28, 0x34, 0x2c,
};

/* the character of the scancode, 0xFF for none; as the original's loops, the
 * last index that matches */
extern "C" uint32_t cyb_password_char(uint32_t scan)
{
    uint32_t result = 0xff, index;

    scan &= 0xffu;
    if (cyb_password[0] == 0x9d) {
        for (index = 0; index < 48; index++)
            if (russian_keys[index] == scan) result = index < 16 ? index + 0x30 : index + 0x70;
    } else {
        for (index = 0; index < 43; index++)
            if (cyb_password_keys[index] == scan) result = index + 0x30;
    }
    return result;
}
