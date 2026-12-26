/* The upstream definition is const. scene2d.h declares a mutable array,
 * so keep the actual reference on the side with the defining type. */
extern const unsigned short gTextPalette[16];
const unsigned short *pc_text_palette(void)
{
    return gTextPalette;
}
