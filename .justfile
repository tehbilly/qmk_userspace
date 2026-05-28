# https://just.systems

default:
    echo 'Hello, world!'

# Compile all targets
compile:
    qmk userspace-compile

# Compile just the Classic 2 Trackball
compile-ploopy:
    qmk compile -kb ploopyco/trackball/rev1_007 -km tehbilly

compile-kbo5000:
    qmk compile -kb keebio/kbo5000/rev1 -km tehbilly
