// include Catch2
#include <catch2/catch_test_macros.hpp>

// what we are testing
#include "scion/linearisation/IntegralConvergence.hpp"

// other includes

// convenience typedefs
using namespace njoy::scion;

SCENARIO( "IntegralConvergence" ) {

  GIVEN( "the default tolerance is used" ) {

    double xLeft = 0.;
    double xRight = 2.;
    double yLeft = 1.;
    double yRight = 3.;

    linearisation::IntegralConvergence< double > chunk( 10., 5. );

    WHEN( "values are compared" ) {

      THEN( "the values are compared correctly" ) {

        // diff < max( 0.001 * 2, 0.001 * 10 / 5 )

        CHECK( false == chunk( 1.000, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 1.900, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 1.990, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 1.999, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 2.000, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 2.001, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 2.010, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 2.100, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 3.000, 2., xLeft, xRight, yLeft, yRight ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "a user defined tolerance" ) {

    double xLeft = 0.;
    double xRight = 2.;
    double yLeft = 1.;
    double yRight = 3.;

    linearisation::IntegralConvergence< double > chunk( 10., 5., 0.01 );

    WHEN( "values are compared" ) {

      THEN( "the values are compared correctly" ) {

        // diff < max( 0.01 * 2, 0.01 * 10 / 5 )

        CHECK( false == chunk( 1.000, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 1.900, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 1.990, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 1.999, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 2.000, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 2.001, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 2.010, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 2.100, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 3.000, 2., xLeft, xRight, yLeft, yRight ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "a zero norm" ) {

    double xLeft = 0.;
    double xRight = 2.;
    double yLeft = 1.;
    double yRight = 3.;

    linearisation::IntegralConvergence< double > chunk( 0., 5. );

    WHEN( "values are compared" ) {

      THEN( "the values are compared correctly" ) {

        // diff < max( 0.001 * 2, 0.001 * 0 / 5 )

        CHECK( false == chunk( 1.000, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 1.900, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 1.990, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 1.999, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 2.000, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( true == chunk( 2.001, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 2.010, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 2.100, 2., xLeft, xRight, yLeft, yRight ) );
        CHECK( false == chunk( 3.000, 2., xLeft, xRight, yLeft, yRight ) );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO
