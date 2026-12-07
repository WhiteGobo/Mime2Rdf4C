set(testsuffix "Mime2Rdf4C::baseiri::")

add_executable(Mime2Rdf4C_test_baseiri
	test_baseiri.c
)

target_link_libraries(Mime2Rdf4C_test_baseiri
	Mime2Rdf4C
)

set(testname "${testsuffix}ttl")
add_test(NAME ${testname}
	COMMAND Mime2Rdf4C_test_baseiri
	ARGS
	"--test-ttl"
)

set_property(TEST ${testname} PROPERTY LABELS "Mime2Rdf4C")

