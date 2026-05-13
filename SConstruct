#!/usr/bin/env python

my_libs = ['GL', 'GLU', 'GLEW', 'SDL2', 'freeimage', 'assimp']
my_libpath = []
#my_incpath = ['core', 'core/graphics', '../thirdparty']
my_incpath = []
my_ccflags = ['-Wall', '-std=c++17', '-O3']

env = Environment(
                  CCFLAGS = my_ccflags
                 )

env.core_sources = []

Export('env')

SConscript(['core/SCons'])

env.Program(
    target = 'Particles_01',
    source = env.core_sources + env.Object(
        ['Particles_01.cpp', 'Wall_03.cpp',
         'GravityField.cpp', 'Platform_01.cpp',
         'Player_06.cpp'],
        CPPPATH = my_incpath
        ),
    LIBS = my_libs,
    LIBPATH = my_libpath
)


env.Program(
    target = 'Particles_02',
    source = env.core_sources + env.Object(
        ['Particles_01.cpp', 'Wall_03.cpp',
         'GravityField.cpp', 'Platform_01.cpp',
         'Player_07.cpp'],
        CPPPATH = my_incpath
        ),
    LIBS = my_libs,
    LIBPATH = my_libpath
)



env.Program(
    target = 'RigidBox_01',
    source = env.core_sources + env.Object(
        ['CameraManipulator.cpp', 'Wall_03.cpp',
         'GravityField.cpp', 'MyRigidBox_01.cpp',
         'RigidBody_01.cpp'],
        CPPPATH = my_incpath
        ),
    LIBS = my_libs,
    LIBPATH = my_libpath
)



env.Program(
    target = 'RigidBody2D_01',
    source = env.core_sources + env.Object(
        ['CameraManipulator.cpp', 'Wall_03.cpp',
         'GravityField.cpp', 'MyRigidRect_01.cpp','Floor2D.cpp',
         'RigidBody2D_01.cpp'],
        CPPPATH = my_incpath
        ),
    LIBS = my_libs,
    LIBPATH = my_libpath
)