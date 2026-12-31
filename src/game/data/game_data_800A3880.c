#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A3880-0x800A3C24 (932 bytes).
 * Original file unknown. The table stands after the last literal of
 * model_effects (0x800A3874) and before the first constant of effects/blood
 * (0x800A3C30), with zero bytes up to a 16-byte boundary on both sides, so it
 * is not part of model_effects's object as that unit stands.
 * Candidates: an object of its own between those two in link order, or a
 * second object holding model_effects's later functions, which the table opens.
 * Read by: model_effects (model_resource_load_by_lookup_selector).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Bank 09 asset index of each model resource number. model_resource_load_by_lookup_selector passes the
 * entry to asset_load_relocated without a bounds check; the count is the extent. */
const s32 gModelResourceAssetIndices[233] = {
    190, 191, 192, 193, 194, 195, 196, 198, 197, 417, 418, 419,
    348, 213, 228, 188, 189, 420, 421, 422, 423, 424, 425, 252,
    201, 202, 255, 229, 204, 205, 206, 207, 208, 209, 210, 211,
    212, 223, 224, 214, 215, 216, 217, 218, 219, 220, 221, 225,
    226, 227, 254, 253, 301, 190, 303, 304, 305, 306, 307, 308,
    309, 310, 311, 315, 316, 317, 318, 319, 320, 321, 322, 323,
    324, 325, 326, 327, 328, 302, 329, 330, 331, 332, 333, 342,
    343, 344, 345, 346, 347, 349, 350, 351, 352, 353, 354, 355,
    356, 357, 358, 359, 360, 334, 361, 362, 363, 364, 365, 366,
    367, 368, 369, 370, 371, 372, 373, 374, 375, 376, 384, 385,
    386, 387, 388, 389, 390, 391, 381, 382, 383, 377, 378, 379,
    380, 392, 393, 394, 395, 396, 397, 398, 399, 400, 312, 313,
    314, 269, 270, 271, 272, 280, 281, 282, 283, 284, 285, 286,
    401, 402, 403, 404, 405, 406, 407, 408, 409, 410, 411, 412,
    413, 414, 415, 416, 287, 288, 289, 290, 291, 292, 335, 293,
    294, 295, 296, 297, 298, 299, 300, 336, 337, 277, 278, 279,
    273, 274, 275, 276, 199, 200, 261, 262, 263, 264, 265, 266,
    267, 268, 256, 257, 258, 259, 260, 230, 231, 232, 233, 234,
    235, 237, 238, 239, 240, 241, 242, 244, 245, 246, 247, 248,
    249, 250, 251, 236, 243,
};
