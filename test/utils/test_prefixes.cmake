set(testsuffix "Mime2Rdf4C::prefixes::")

add_executable(Mime2Rdf4C_test_prefixes
	test_prefixes.c
)

target_link_libraries(Mime2Rdf4C_test_prefixes
	Mime2Rdf4C
)

set(testname "${testsuffix}rifps1")
add_test(NAME ${testname}
	COMMAND Mime2Rdf4C_test_prefixes
	ARGS
	"--test-rifps1"
)

set_property(TEST ${testname} PROPERTY LABELS "Mime2Rdf4C")

set(testname "${testsuffix}rifps2")
add_test(NAME ${testname}
	COMMAND Mime2Rdf4C_test_prefixes
	ARGS
	"--test-rifps2"
)

set_property(TEST ${testname} PROPERTY LABELS "Mime2Rdf4C")
