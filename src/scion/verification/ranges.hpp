#ifndef NJOY_SCION_VERIFICATION_RANGES
#define NJOY_SCION_VERIFICATION_RANGES

// system includes
#include <algorithm>
#include <functional>
#include <iterator>

// other includes

namespace njoy {
namespace scion {
namespace verification {

/** @brief Verify if two ranges are the same size
 *
 *  @param[in] left    the left range
 *  @param[in] right   the right range
 */
template < typename LeftRange, typename RightRange >
bool isSameSize( const LeftRange& left, const RightRange& right ) {

  return std::size( left ) == std::size( right );
}

/** @brief Verify if a range is at least of a given size
 *
 *  @param[in] first    the iterator to the first element of the range
 *  @param[in] last     the iterator to the end of the range
 *  @param[in] size     the size
 */
template < typename Iterator >
bool isAtLeastOfSize( const Iterator& first, const Iterator& last, std::size_t size ) {

  return size <= std::distance( first, last );
}

/** @brief Verify if a range is at least of a given size
 *
 *  @param[in] range    the range
 *  @param[in] size     the size
 */
template < typename Range >
bool isAtLeastOfSize( const Range& range, std::size_t size ) {

  return size <= std::size( range );
}

/** @brief Verify if a range is empty
 *
 *  @param[in] first    the iterator to the first element of the range
 *  @param[in] last     the iterator to the end of the range
 */
template < typename Iterator >
bool isEmpty( const Iterator& first, const Iterator& last ) {

  return first == last;
}

/** @brief Verify if a range is empty
 *
 *  @param[in] range    the range
 */
template < typename Range >
bool isEmpty( const Range& range ) {

  return isEmpty( std::begin( range ), std::end( range ) );
}

/** @brief Verify if a range is sorted
 *
 *  @param[in] first    the iterator to the first element of the range
 *  @param[in] last     the iterator to the end of the range
 */
template < typename Iterator >
bool isSorted( const Iterator& first, const Iterator& last ) {

  return std::is_sorted( first, last );
}

/** @brief Verify if a range is sorted
 *
 *  @param[in] range    the range
 */
template < typename Range >
bool isSorted( const Range& range ) {

  return isSorted( std::begin( range ), std::end( range ) );
}

/** @brief Verify if a range consists of unique elements
 *
 *  It is assumed that the range being tested is sorted.
 *
 *  @param[in] first    the iterator to the first element of the range
 *  @param[in] last     the iterator to the end of the range
 */
template < typename Iterator >
bool isUnique( const Iterator& first, const Iterator& last ) {

  return last == std::adjacent_find( first, last );
}

/** @brief Verify if a range consists of unique elements
 *
 *  It is assumed that the range being tested is sorted.
 *
 *  @param[in] range    the range
 */
template < typename Range >
bool isUnique( const Range& range ) {

  return isUnique( std::begin( range ), std::end( range ) );
}

/** @brief Verify if a range consists of the same element
 *
 *  @param[in] first    the iterator to the first element of the range
 *  @param[in] last     the iterator to the end of the range
 */
template < typename Iterator >
bool isAllSameElement( const Iterator& first, const Iterator& last ) {

  return last == std::adjacent_find( first, last, std::not_equal_to{} );
}

/** @brief Verify if a range consists of the same element
 *
 *  @param[in] range    the range
 */
template < typename Range >
bool isAllSameElement( const Range& range ) {

  return isAllSameElement( std::begin( range ), std::end( range ) );
}

/** @brief Verify if a range consists of elements that are all larger than
 *         a value
 *
 *  @param[in] first    the iterator to the first element of the range
 *  @param[in] last     the iterator to the end of the range
 *  @param[in] value    the value to test against
 */
template < typename Iterator, typename Value >
bool isAllLargerThan( const Iterator& first, const Iterator& last, const Value& value ) {

  return std::all_of( first, last, [&] ( auto&& element ) { return element > value; } );
}

/** @brief Verify if a range consists of elements that are all larger than
 *         a value
 *
 *  @param[in] range    the range
 *  @param[in] value    the value to test against
 */
template < typename Range, typename Value >
bool isAllLargerThan( const Range& range, const Value& value ) {

  return isAllLargerThan( std::begin( range ), std::end( range ), value );
}

/** @brief Verify if a range consists of elements that are all larger than or
 *         equal to a value
 *
 *  @param[in] first    the iterator to the first element of the range
 *  @param[in] last     the iterator to the end of the range
 *  @param[in] value    the value to test against
 */
template < typename Iterator, typename Value >
bool isAllLargerThanOrEqualTo( const Iterator& first, const Iterator& last, const Value& value ) {

  return std::all_of( first, last, [&] ( auto&& element ) { return element >= value; } );
}

/** @brief Verify if a range consists of elements that are all larger than or
 *         equal to a value
 *
 *  @param[in] range    the range
 *  @param[in] value    the value to test against
 */
template < typename Range, typename Value >
bool isAllLargerThanOrEqualTo( const Range& range, const Value& value ) {

  return isAllLargerThanOrEqualTo( std::begin( range ), std::end( range ), value );
}

/** @brief Verify if a range consists of elements that are all less than
 *         a value
 *
 *  @param[in] first    the iterator to the first element of the range
 *  @param[in] last     the iterator to the end of the range
 *  @param[in] value    the value to test against
 */
template < typename Iterator, typename Value >
bool isAllLessThan( const Iterator& first, const Iterator& last, const Value& value ) {

  return std::all_of( first, last, [&] ( auto&& element ) { return element < value; } );
}

/** @brief Verify if a range consists of elements that are all less than
 *         a value
 *
 *  @param[in] range    the range
 *  @param[in] value    the value to test against
 */
template < typename Range, typename Value >
bool isAllLessThan( const Range& range, const Value& value ) {

  return isAllLessThan( std::begin( range ), std::end( range ), value );
}

/** @brief Verify if a range consists of elements that are all less than or
 *         equal to a value
 *
 *  @param[in] first    the iterator to the first element of the range
 *  @param[in] last     the iterator to the end of the range
 *  @param[in] value    the value to test against
 */
template < typename Iterator, typename Value >
bool isAllLessThanOrEqualTo( const Iterator& first, const Iterator& last, const Value& value ) {

  return std::all_of( first, last, [&] ( auto&& element ) { return element <= value; } );
}

/** @brief Verify if a range consists of elements that are all less than or
 *         equal to a value
 *
 *  @param[in] range    the range
 *  @param[in] value    the value to test against
 */
template < typename Range, typename Value >
bool isAllLessThanOrEqualTo( const Range& range, const Value& value ) {

  return isAllLessThanOrEqualTo( std::begin( range ), std::end( range ), value );
}

} // math namespace
} // scion namespace
} // njoy namespace

#endif
