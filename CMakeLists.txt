cmake_minimum_required(VERSION 3.20)
project(chess_ncurses LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 1. Core: chess rules, no ncurses
add_library(chess_core
    board/pos.cpp
    board/board.cpp
    board/castling.cpp
    board/fen.cpp
    board/pieces/piece.cpp
    board/pieces/piece_factory.cpp
    board/pieces/pawn.cpp
    board/pieces/knight.cpp
    board/pieces/bishop.cpp
    board/pieces/rook.cpp
    board/pieces/queen.cpp
    board/pieces/king.cpp
)
target_include_directories(chess_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(chess_core PRIVATE -Wall -Wextra)
target_compile_options(chess_core PUBLIC -fsanitize=undefined -fno-sanitize-recover=all)
target_link_options(chess_core PUBLIC -fsanitize=undefined)

# 2. UI: the only target that knows about ncurses
set(CURSES_NEED_WIDE TRUE)
find_package(Curses REQUIRED)

add_executable(chess_tui main.cpp)
target_include_directories(chess_tui PRIVATE ${CURSES_INCLUDE_DIRS})
target_link_libraries(chess_tui PRIVATE chess_core ${CURSES_LIBRARIES})
target_compile_options(chess_tui PRIVATE -Wall -Wextra)

enable_testing()
add_executable(chess_tests tests/pos_test.cpp)
target_link_libraries(chess_tests PRIVATE chess_core)
add_test(NAME pos COMMAND chess_tests)

add_executable(rook_tests tests/rook_test.cpp)
target_link_libraries(rook_tests PRIVATE chess_core)
add_test(NAME rook COMMAND rook_tests)
set_tests_properties(rook PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(knight_tests tests/knight_test.cpp)
target_link_libraries(knight_tests PRIVATE chess_core)
add_test(NAME knight COMMAND knight_tests)
set_tests_properties(knight PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(pawn_tests tests/pawn_test.cpp)
target_link_libraries(pawn_tests PRIVATE chess_core)
add_test(NAME pawn COMMAND pawn_tests)
set_tests_properties(pawn PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(pawn_edge_tests tests/pawn_edge_test.cpp)
target_link_libraries(pawn_edge_tests PRIVATE chess_core)
add_test(NAME pawn_edge COMMAND pawn_edge_tests)
set_tests_properties(pawn_edge PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(rook_blocked_tests tests/rook_blocked_test.cpp)
target_link_libraries(rook_blocked_tests PRIVATE chess_core)
add_test(NAME rook_blocked COMMAND rook_blocked_tests)
set_tests_properties(rook_blocked PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(capture_tests tests/capture_test.cpp)
target_link_libraries(capture_tests PRIVATE chess_core)
add_test(NAME capture COMMAND capture_tests)
set_tests_properties(capture PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(check_tests tests/check_test.cpp)
target_link_libraries(check_tests PRIVATE chess_core)
add_test(NAME check COMMAND check_tests)
set_tests_properties(check PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(pawn_blocked_tests tests/pawn_blocked_test.cpp)
target_link_libraries(pawn_blocked_tests PRIVATE chess_core)
add_test(NAME pawn_blocked COMMAND pawn_blocked_tests)
set_tests_properties(pawn_blocked PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(pawn_capture_tests tests/pawn_capture_test.cpp)
target_link_libraries(pawn_capture_tests PRIVATE chess_core)
add_test(NAME pawn_capture COMMAND pawn_capture_tests)
set_tests_properties(pawn_capture PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(pawn_double_step_tests tests/pawn_double_step_test.cpp)
target_link_libraries(pawn_double_step_tests PRIVATE chess_core)
add_test(NAME pawn_double_step COMMAND pawn_double_step_tests)
set_tests_properties(pawn_double_step PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(en_passant_capture_tests tests/en_passant_capture_test.cpp)
target_link_libraries(en_passant_capture_tests PRIVATE chess_core)
add_test(NAME en_passant_capture COMMAND en_passant_capture_tests)
set_tests_properties(en_passant_capture PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(en_passant_rules_tests tests/en_passant_rules_test.cpp)
target_link_libraries(en_passant_rules_tests PRIVATE chess_core)
add_test(NAME en_passant_rules COMMAND en_passant_rules_tests)
set_tests_properties(en_passant_rules PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(stalemate_tests tests/stalemate_test.cpp)
target_link_libraries(stalemate_tests PRIVATE chess_core)
add_test(NAME stalemate COMMAND stalemate_tests)
set_tests_properties(stalemate PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(checkmate_tests tests/checkmate_test.cpp)
target_link_libraries(checkmate_tests PRIVATE chess_core)
add_test(NAME checkmate COMMAND checkmate_tests)
set_tests_properties(checkmate PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(promotion_tests tests/promotion_test.cpp)
target_link_libraries(promotion_tests PRIVATE chess_core)
add_test(NAME promotion COMMAND promotion_tests)
set_tests_properties(promotion PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(castling_tests tests/castling_test.cpp)
target_link_libraries(castling_tests PRIVATE chess_core)
add_test(NAME castling COMMAND castling_tests)
set_tests_properties(castling PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(castling_rules_tests tests/castling_rules_test.cpp)
target_link_libraries(castling_rules_tests PRIVATE chess_core)
add_test(NAME castling_rules COMMAND castling_rules_tests)
set_tests_properties(castling_rules PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(fen_pieces_tests tests/fen_pieces_test.cpp)
target_link_libraries(fen_pieces_tests PRIVATE chess_core)
add_test(NAME fen_pieces COMMAND fen_pieces_tests)
set_tests_properties(fen_pieces PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(fen_turn_tests tests/fen_turn_test.cpp)
target_link_libraries(fen_turn_tests PRIVATE chess_core)
add_test(NAME fen_turn COMMAND fen_turn_tests)
set_tests_properties(fen_turn PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(fen_castling_tests tests/fen_castling_test.cpp)
target_link_libraries(fen_castling_tests PRIVATE chess_core)
add_test(NAME fen_castling COMMAND fen_castling_tests)
set_tests_properties(fen_castling PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(fen_en_passant_tests tests/fen_en_passant_test.cpp)
target_link_libraries(fen_en_passant_tests PRIVATE chess_core)
add_test(NAME fen_en_passant COMMAND fen_en_passant_tests)
set_tests_properties(fen_en_passant PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(fen_en_passant_invalid_tests tests/fen_en_passant_invalid_test.cpp)
target_link_libraries(fen_en_passant_invalid_tests PRIVATE chess_core)
add_test(NAME fen_en_passant_invalid COMMAND fen_en_passant_invalid_tests)
set_tests_properties(fen_en_passant_invalid PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(fen_malformed_tests tests/fen_malformed_test.cpp)
target_link_libraries(fen_malformed_tests PRIVATE chess_core)
add_test(NAME fen_malformed COMMAND fen_malformed_tests)
set_tests_properties(fen_malformed PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure

add_executable(fen_impossible_tests tests/fen_impossible_test.cpp)
target_link_libraries(fen_impossible_tests PRIVATE chess_core)
add_test(NAME fen_impossible COMMAND fen_impossible_tests)
set_tests_properties(fen_impossible PROPERTIES TIMEOUT 2)  # turn an infinite loop into a failure
