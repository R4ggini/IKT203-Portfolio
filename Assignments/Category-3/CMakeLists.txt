# "ON" = build Option 1, "OFF" = build Option 2.
option(BUILD_CATEGORY_3_OPTION_1 "Build Assignment-Category 3 Option 1 (Standard)" OFF)

add_executable(Category-3
    main.cpp
        Option-2/Classes/TRedBlackTree.hpp
        Option-2/Classes/TRedBlackNode.hpp
        Option-2/Classes/TBinarySearchTree.hpp
        Option-2/Classes/TBinarySearchNode.hpp
        Option-2/Classes/TSymbolTable.hpp
        Option-2/Classes/TVariable.cpp
        Option-2/Classes/TVariable.h
        Option-2/Classes/Interface.cpp
        Option-2/Classes/Interface.h
        Option-2/Classes/TTokenizer.hpp
        Option-2/Classes/TExpressionNode.cpp
        Option-2/Classes/TExpressionNode.h
        Option-2/Classes/TParser.cpp
        Option-2/Classes/TParser.h
        Option-2/Classes/TCalculator.cpp
        Option-2/Classes/TCalculator.h
)

# Conditionally add the correct source file
if(BUILD_CATEGORY_3_OPTION_1)
    # If ON, add option1.cpp and define 'ASSIGNMENT_OPTION=1' for C++
    target_sources(Category-3
      PRIVATE
        "Option-1/app.cpp" 
        "Option-1/app.h"
    )
    target_compile_definitions(Category-3 PRIVATE "CATEGORY_3_OPTION=1")
else()
    # If OFF, add option2.cpp and define 'ASSIGNMENT_OPTION=2' for C++
    target_sources(Category-3
      PRIVATE
        "Option-2/app.cpp" 
        "Option-2/app.h"
    )
    target_compile_definitions(Category-3 PRIVATE "CATEGORY_3_OPTION=2")
endif()

target_link_libraries(Category-3 PRIVATE StructureReader)
target_link_libraries(Category-3 PUBLIC DebugUtils)


add_custom_command(TARGET Category-3 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E echo "Category-3 post-build step, add any additional commands here if needed..."
)
