# Anonymous usage statistics, see src/stats.h. Only release builds of this project pass the
# address of its relay, so other builds never report. The environment variable of the same
# name reaches packaging scripts that start fresh. The Aptabase key stays in the relay.
set(NOVA_STATS_URL "$ENV{NOVA_STATS_URL}" CACHE STRING "Address of the statistics relay. Empty builds the client without usage statistics")
if(NOVA_STATS_URL AND NOT NOVA_STATS_URL MATCHES "^https://[A-Za-z0-9.-]+/report$")
  message(FATAL_ERROR "NOVA_STATS_URL must be the relay's address, such as https://stats.example.org/report. Never put an Aptabase key here.")
endif()
set(nova_stats_url "${NOVA_STATS_URL}")
if(nova_branded)
  set(nova_stats_url "") # Someone else's product does not report to this project.
endif()
if(nova_stats_url)
  message(STATUS "Anonymous usage statistics: built in, off until someone agrees")
else()
  message(STATUS "Anonymous usage statistics: not in this build")
endif()
