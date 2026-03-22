# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/albert/Desktop/dimsnap/build/_deps/qhotkey-src"
  "/home/albert/Desktop/dimsnap/build/_deps/qhotkey-build"
  "/home/albert/Desktop/dimsnap/build/_deps/qhotkey-subbuild/qhotkey-populate-prefix"
  "/home/albert/Desktop/dimsnap/build/_deps/qhotkey-subbuild/qhotkey-populate-prefix/tmp"
  "/home/albert/Desktop/dimsnap/build/_deps/qhotkey-subbuild/qhotkey-populate-prefix/src/qhotkey-populate-stamp"
  "/home/albert/Desktop/dimsnap/build/_deps/qhotkey-subbuild/qhotkey-populate-prefix/src"
  "/home/albert/Desktop/dimsnap/build/_deps/qhotkey-subbuild/qhotkey-populate-prefix/src/qhotkey-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/albert/Desktop/dimsnap/build/_deps/qhotkey-subbuild/qhotkey-populate-prefix/src/qhotkey-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/albert/Desktop/dimsnap/build/_deps/qhotkey-subbuild/qhotkey-populate-prefix/src/qhotkey-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
