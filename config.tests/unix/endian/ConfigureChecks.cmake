###########################################
#                                         #
#  Improvements and feedback are welcome  #
#                                         #
#  This file is released under GPL >= 3   #
#                                         #
###########################################


##### test big/little endian

include(TestBigEndian)
test_big_endian(WORDS_BIGENDIAN)

if( ${WORDS_BIGENDIAN} )
    set( _ENDIAN "TQ_BIG_ENDIAN" )
 else()
    set( _ENDIAN "TQ_LITTLE_ENDIAN" )
endif()
