#ifndef __INT_TO_ROMAN_H
#define __INT_TO_ROMAN_H

/// <summary>
/// Converts a positive non-zero integer to a Roman numeral.
/// </summary>
/// <param name="num">The int to convert.</param>
/// <returns>The corresponding Roman numeral in string form.</returns>
constexpr inline std::string int_to_roman(int num) {
    assert(num > 0);
    std::string roman = "";
    while (num > 0) {
        if (num >= 1000) {
            num -= 1000;
            roman += "M";
            continue;
        } else if (num >= 900) {
            num -= 900;
            roman += "CM";
            continue;
        } else if (num >= 500) {
            num -= 500;
            roman += "D";
            continue;
        } else if (num >= 400) {
            num -= 400;
            roman += "CD";
            continue;
        } else if (num >= 100) {
            num -= 100;
            roman += "C";
            continue;
        } else if (num >= 90) {
            num -= 90;
            roman += "XC";
            continue;
        } else if (num >= 50) {
            num -= 50;
            roman += "L";
            continue;
        } else if (num >= 40) {
            num -= 40;
            roman += "XL";
            continue;
        } else if (num >= 10) {
            num -= 10;
            roman += "X";
            continue;
        } else if (num >= 9) {
            num -= 9;
            roman += "IX";
            continue;
        } else if (num >= 5) {
            num -= 5;
            roman += "V";
            continue;
        } else if (num >= 4) {
            num -= 4;
            roman += "IV";
            continue;
        } else {
            while (num > 0) {
                num--;
                roman += "I";
            }
        }
    }
    return roman;
}

#endif
