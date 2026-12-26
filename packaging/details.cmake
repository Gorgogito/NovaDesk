# Every Windows file says what it is, who made it and which version it has.
# Security software and the people who run it look for that first.
set(details_company "NovaDesk")
set(details_product "NovaDesk")
function(nova_details name file type text)
  set(details_name "${name}")
  set(details_file "${file}")
  set(details_type "${type}")
  set(details_text "${text}")
  configure_file("${CMAKE_SOURCE_DIR}/packaging/details.rc.in" "${CMAKE_CURRENT_BINARY_DIR}/details/${name}.rc" @ONLY)
endfunction()
# A program: its details, and the manifest that names the versions of Windows it is for.
function(nova_describe target text)
  nova_details(${target} "${target}.exe" VFT_APP "${text}")
  target_sources(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/details/${target}.rc")
  nova_manifest(${target})
endfunction()
function(nova_manifest target)
  if(MSVC)
    target_sources(${target} PRIVATE "${CMAKE_SOURCE_DIR}/packaging/windows.manifest")
  endif()
endfunction()
# Signs a file right after it was linked, so that hashes of it that other
# programs hold are those of the signed file. For example:
#   -DNOVA_SIGN_COMMAND="signtool;sign;/fd;SHA256;/tr;http://timestamp.digicert.com;/td;SHA256;/n;Name"
# The environment variable of the same name does it too, for packaging/windows.ps1.
set(NOVA_SIGN_COMMAND "$ENV{NOVA_SIGN_COMMAND}" CACHE STRING "Command that signs the Windows file given as its last argument")
function(nova_sign target)
  if(NOVA_SIGN_COMMAND)
    add_custom_command(TARGET ${target} POST_BUILD COMMAND ${NOVA_SIGN_COMMAND} "$<TARGET_FILE:${target}>" VERBATIM)
  endif()
endfunction()
