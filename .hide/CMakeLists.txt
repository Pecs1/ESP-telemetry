file(GLOB_RECURSE SHARED_SRCS "../atria/*.cpp")
file(GLOB_RECURSE
    SHARED_ENV
    "../boards/${BOARD_ENV_PATH}/*.cpp"
    "../boards/${BOARD_ENV_PATH}/*.h")
idf_component_register(
    SRCS 
        ${SHARED_ENV}
        ${SHARED_SRCS}
    PRIV_INCLUDE_DIRS 
        ".."
        "../boards/${BOARD_ENV_PATH}"
)
