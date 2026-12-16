// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 The FreeCAD project association AISBL
// SPDX-FileNotice: Part of the FreeCAD project.
/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/

#include "Sha1.h"

#include <cstddef>
#include <string>

#include <openssl/evp.h>

#include "Exception.h"

std::array<std::uint8_t, 20> Base::sha1Digest(BytesView bytes)
{
    std::array<std::uint8_t, 20> out {};
    // EVP_Digest() writes up to EVP_MAX_MD_SIZE bytes, for SHA-1 exactly 20.
    if (EVP_Digest(bytes.data(), bytes.size(), out.data(), nullptr, EVP_sha1(), nullptr) != 1) {
        throw Base::RuntimeError("SHA-1 digest is not available");
    }
    return out;
}

std::string Base::sha1HexDigest(BytesView bytes)
{
    static constexpr char hex[] = "0123456789abcdef";
    const auto digest = sha1Digest(bytes);
    std::string out(digest.size() * 2, '0');
    for (std::size_t i = 0; i < digest.size(); ++i) {
        out[i * 2] = hex[(digest[i] >> 4U) & 0x0FU];
        out[i * 2 + 1] = hex[digest[i] & 0x0FU];
    }
    return out;
}
