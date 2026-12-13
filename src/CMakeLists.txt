configure_file(Mime2Rdf4C.h.in "${PROJECT_BINARY_DIR}/Mime2Rdf4C.h")

add_library(Mime2Rdf4C
	Mime2Rdf4C.c
	Mime2Rdf4CSerializer.c
	utils.c
	"${PROJECT_BINARY_DIR}/Mime2Rdf4C.h"
)

target_link_libraries(Mime2Rdf4C PUBLIC
	CInterfaceOxJsonld
	NQuadsRDF
	CInterfaceOxTTL
	CInterfaceRIF
)

target_link_libraries(Mime2Rdf4C PRIVATE
	TurtleSerializer
)

target_include_directories(Mime2Rdf4C PUBLIC
	"${PROJECT_BINARY_DIR}"
)
