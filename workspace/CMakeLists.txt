CMAKE_MINIMUM_REQUIRED(VERSION 3.10)
PROJECT (TENIS)

INCLUDE_DIRECTORIES(${PROJECT_SOURCE_DIR}/include)

SET(COMMON_SRCS

    src/Esfera.cpp
    src/Plano.cpp
    src/Raqueta.cpp
    src/Vector2D.cpp
    
)

#ADD_EXECUTABLE(tenis src/tenis.cpp ${COMMON_SRCS})
add_executable(logger src/logger.cpp)

#TARGET_LINK_LIBRARIES(tenis glut GL GLU)

add_executable(bot src/bot.cpp)
#TARGET_LINK_LIBRARIES(bot ${LIBS})

add_executable(servidor src/servidor.cpp src/MundoServidor.cpp ${COMMON_SRCS})
add_executable(cliente src/cliente.cpp src/MundoCliente.cpp ${COMMON_SRCS}) 

TARGET_LINK_LIBRARIES(servidor glut GL GLU)
TARGET_LINK_LIBRARIES(cliente glut GL GLU)

find_package(Threads REQUIRED)
target_link_libraries(servidor Threads::Threads)
