// include Catch2
#include <catch2/catch_test_macros.hpp>

// what we are testing
#include "scion/verification/ranges.hpp"

// other includes

// convenience typedefs
using namespace njoy::scion;

SCENARIO( "verification ranges" ) {

  GIVEN( "various containers" ) {

    std::vector< double > empty = {};
    std::vector< double > size1 = { 1. };
    std::vector< double > size2 = { 1., 2. };
    std::vector< double > sorted = { 1., 2., 3. };
    std::vector< double > unsorted = { 3., 2., 1. };
    std::vector< double > unique = { 1., 2., 3. };
    std::vector< double > notunique = { 1., 2., 2., 3. };
    std::vector< double > same = { 1., 1., 1., 1. };

    WHEN( "the verification functions are called using iterators" ) {

      THEN( "the right result is returned" ) {

        CHECK( true == verification::isAtLeastOfSize( size1.begin(), size1.end(), 1 ) );
        CHECK( false == verification::isAtLeastOfSize( size1.begin(), size1.end(), 2 ) );
        CHECK( true == verification::isAtLeastOfSize( size2.begin(), size2.end(), 1 ) );
        CHECK( true == verification::isAtLeastOfSize( size2.begin(), size2.end(), 2 ) );

        CHECK( true == verification::isEmpty( empty.begin(), empty.end() ) );
        CHECK( false == verification::isEmpty( size1.begin(), size1.end() ) );

        CHECK( true == verification::isSorted( empty.begin(), empty.end() ) );
        CHECK( true == verification::isSorted( size1.begin(), size1.end() ) );
        CHECK( true == verification::isSorted( sorted.begin(), sorted.end() ) );
        CHECK( false == verification::isSorted( unsorted.begin(), unsorted.end() ) );

        CHECK( true == verification::isUnique( empty.begin(), empty.end() ) );
        CHECK( true == verification::isUnique( size1.begin(), size1.end() ) );
        CHECK( true == verification::isUnique( unique.begin(), unique.end() ) );
        CHECK( false == verification::isUnique( notunique.begin(), notunique.end() ) );

        CHECK( false == verification::isAllSameElement( unique.begin(), unique.end() ) );
        CHECK( true == verification::isAllSameElement( same.begin(), same.end() ) );

        CHECK( true == verification::isAllLargerThan( unsorted.begin(), unsorted.end(), 0 ) );
        CHECK( false == verification::isAllLargerThan( unsorted.begin(), unsorted.end(), 1. ) );
        CHECK( true == verification::isAllLargerThanOrEqualTo( unsorted.begin(), unsorted.end(), 0 ) );
        CHECK( true == verification::isAllLargerThanOrEqualTo( unsorted.begin(), unsorted.end(), 1 ) );

        CHECK( true == verification::isAllLessThan( unsorted.begin(), unsorted.end(), 4 ) );
        CHECK( false == verification::isAllLessThan( unsorted.begin(), unsorted.end(), 3. ) );
        CHECK( true == verification::isAllLessThanOrEqualTo( unsorted.begin(), unsorted.end(), 4 ) );
        CHECK( true == verification::isAllLessThanOrEqualTo( unsorted.begin(), unsorted.end(), 3 ) );
      } // THEN
    } // WHEN

    WHEN( "the verification functions are called using ranges" ) {

      THEN( "the right result is returned" ) {

        CHECK( true == verification::isSameSize( size1, size1 ) );
        CHECK( false == verification::isSameSize( size1, size2 ) );
        CHECK( true == verification::isSameSize( sorted, unsorted ) );
        CHECK( false == verification::isSameSize( sorted, notunique ) );

        CHECK( true == verification::isAtLeastOfSize( size1, 1 ) );
        CHECK( false == verification::isAtLeastOfSize( size1, 2 ) );
        CHECK( true == verification::isAtLeastOfSize( size2, 1 ) );
        CHECK( true == verification::isAtLeastOfSize( size2, 2 ) );

        CHECK( true == verification::isEmpty( empty ) );
        CHECK( false == verification::isEmpty( size1 ) );

        CHECK( true == verification::isSorted( empty ) );
        CHECK( true == verification::isSorted( size1 ) );
        CHECK( true == verification::isSorted( sorted ) );
        CHECK( false == verification::isSorted( unsorted ) );

        CHECK( true == verification::isUnique( empty ) );
        CHECK( true == verification::isUnique( size1 ) );
        CHECK( true == verification::isUnique( unique ) );
        CHECK( false == verification::isUnique( notunique ) );

        CHECK( false == verification::isAllSameElement( unique ) );
        CHECK( true == verification::isAllSameElement( same ) );

        CHECK( true == verification::isAllLargerThan( unsorted, 0 ) );
        CHECK( false == verification::isAllLargerThan( unsorted, 1. ) );
        CHECK( true == verification::isAllLargerThanOrEqualTo( unsorted, 0 ) );
        CHECK( true == verification::isAllLargerThanOrEqualTo( unsorted, 1 ) );

        CHECK( true == verification::isAllLessThan( unsorted, 4 ) );
        CHECK( false == verification::isAllLessThan( unsorted, 3. ) );
        CHECK( true == verification::isAllLessThanOrEqualTo( unsorted, 4 ) );
        CHECK( true == verification::isAllLessThanOrEqualTo( unsorted, 3 ) );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO
