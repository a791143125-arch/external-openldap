############################################################################
# CMakeLists.txt
# Copyright (C) 2010-2021  Belledonne Communications, Grenoble France
#
############################################################################
#
# This program is free software; you can redistribute it and/or
# modify it under the terms of the GNU General Public License
# as published by the Free Software Foundation; either version 2
# of the License, or (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software
# Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
#
############################################################################

set(LBER_SOURCE_FILES
    assert.c
    bprint.c
    debug.c
    decode.c
    encode.c
    io.c
    memory.c
    options.c
    sockbuf.c
    stdio.c
)

if(WIN32)
    list(APPEND LBER_SOURCE_FILES nt_err.c)
endif()

add_library(lber ${LBER_SOURCE_FILES})

if(BUILD_SHARED_LIBS)
    set_target_properties(lber PROPERTIES VERSION ${OPENLDAP_SO_VERSION} SOVERSION ${OPENLDAP_SO_SOVERSION})
endif()

target_include_directories(lber
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        .
        ${PROJECT_BINARY_DIR}
)

list(APPEND OPENLDAP_EXTRA_TARGETS lber)
set(OPENLDAP_EXTRA_TARGETS ${OPENLDAP_EXTRA_TARGETS} PARENT_SCOPE)
