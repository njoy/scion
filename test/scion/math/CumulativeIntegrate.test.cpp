// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "scion/math/CumulativeIntegrate.hpp"

// other includes
#include "scion/math/InterpolationTable.hpp"
#include "scion/math/ConstantWeightFunction.hpp"
#include "scion/math/MeanWeightFunction.hpp"

// convenience typedefs
using namespace njoy::scion;
template < typename X, typename Y = X >
using InterpolationTable = math::InterpolationTable< X, Y >;
using InterpolationType = interpolation::InterpolationType;
using ConstantWeightFunction = math::ConstantWeightFunction< double, double >;
using MeanWeightFunction = math::MeanWeightFunction< double >;

SCENARIO( "CumulativeIntegrate" ) {

  ConstantWeightFunction constant( 1. );
  MeanWeightFunction mean;

  GIVEN( "no tables" ) {

    WHEN( "the grid is given" ) {

      THEN( "the cumulative integral of the weight function is calculated" ) {

        auto result = math::cumulativeIntegrate( { 1., 2., 3., 4. }, constant );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 0., WithinRel( result[0] ) );
        CHECK_THAT( 1., WithinRel( result[1] ) );
        CHECK_THAT( 2., WithinRel( result[2] ) );
        CHECK_THAT( 3., WithinRel( result[3] ) );

        result = math::cumulativeIntegrate( { 1., 2., 3., 4. }, mean );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 0. , WithinRel( result[0] ) );
        CHECK_THAT( 1.5, WithinRel( result[1] ) );
        CHECK_THAT( 4. , WithinRel( result[2] ) );
        CHECK_THAT( 7.5, WithinRel( result[3] ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "a single lin-lin table without jumps" ) {

    InterpolationTable< double > f( { 1., 2., 3., 4. }, { 4., 3., 2., 1. } );

    WHEN( "the grid is the table grid" ) {

      THEN( "the cumulative integral is calculated correctly" ) {

        auto result = math::cumulativeIntegrate( { 1., 2., 3., 4. }, constant, f );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 0. , WithinRel( result[0] ) );
        CHECK_THAT( 3.5, WithinRel( result[1] ) );
        CHECK_THAT( 6. , WithinRel( result[2] ) );
        CHECK_THAT( 7.5, WithinRel( result[3] ) );
      } // THEN
    } // WHEN

    WHEN( "the grid extends beyond the table and has points inside panels" ) {

      std::vector< double > grid = { 0., 1., 1.5, 2.5, 4., 5. };

      THEN( "values below the domain are zero and values above it are the total" ) {

        auto result = math::cumulativeIntegrate( grid, constant, f );
        REQUIRE( 6 == result.size() );
        CHECK_THAT( 0.   , WithinRel( result[0] ) );
        CHECK_THAT( 0.   , WithinRel( result[1] ) );
        CHECK_THAT( 1.875, WithinRel( result[2] ) );
        CHECK_THAT( 4.875, WithinRel( result[3] ) );
        CHECK_THAT( 7.5  , WithinRel( result[4] ) );
        CHECK_THAT( 7.5  , WithinRel( result[5] ) );
      } // THEN
    } // WHEN

    WHEN( "the grid contains duplicate values" ) {

      THEN( "the cumulative value is repeated for every duplicate" ) {

        // duplicates in the interior of the grid
        auto result = math::cumulativeIntegrate( { 1., 2., 2., 3., 3., 3., 4. }, constant, f );
        REQUIRE( 7 == result.size() );
        CHECK_THAT( 0. , WithinRel( result[0] ) );
        CHECK_THAT( 3.5, WithinRel( result[1] ) );
        CHECK_THAT( 3.5, WithinRel( result[2] ) );
        CHECK_THAT( 6. , WithinRel( result[3] ) );
        CHECK_THAT( 6. , WithinRel( result[4] ) );
        CHECK_THAT( 6. , WithinRel( result[5] ) );
        CHECK_THAT( 7.5, WithinRel( result[6] ) );

        // duplicate at the beginning of the grid
        result = math::cumulativeIntegrate( { 1., 1., 2., 4. }, constant, f );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 0. , WithinRel( result[0] ) );
        CHECK_THAT( 0. , WithinRel( result[1] ) );
        CHECK_THAT( 3.5, WithinRel( result[2] ) );
        CHECK_THAT( 7.5, WithinRel( result[3] ) );

        // duplicate at the end of the grid
        result = math::cumulativeIntegrate( { 1., 4., 4. }, constant, f );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 0. , WithinRel( result[0] ) );
        CHECK_THAT( 7.5, WithinRel( result[1] ) );
        CHECK_THAT( 7.5, WithinRel( result[2] ) );

        // duplicate beyond the end of the table
        result = math::cumulativeIntegrate( { 1., 2.5, 5., 5. }, constant, f );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 0.   , WithinRel( result[0] ) );
        CHECK_THAT( 4.875, WithinRel( result[1] ) );
        CHECK_THAT( 7.5  , WithinRel( result[2] ) );
        CHECK_THAT( 7.5  , WithinRel( result[3] ) );
      } // THEN
    } // WHEN

    WHEN( "the grid does not overlap with the table" ) {

      THEN( "all values are zero" ) {

        auto result = math::cumulativeIntegrate( { 5., 6., 7. }, constant, f );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 0., WithinRel( result[0] ) );
        CHECK_THAT( 0., WithinRel( result[1] ) );
        CHECK_THAT( 0., WithinRel( result[2] ) );

        result = math::cumulativeIntegrate( { -1., 0., 0.5 }, constant, f );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 0., WithinRel( result[0] ) );
        CHECK_THAT( 0., WithinRel( result[1] ) );
        CHECK_THAT( 0., WithinRel( result[2] ) );
      } // THEN
    } // WHEN

    WHEN( "the grid is empty or has a single value" ) {

      THEN( "the result has the same size as the grid" ) {

        auto empty = math::cumulativeIntegrate( std::vector< double >{}, constant, f );
        CHECK( 0 == empty.size() );

        auto single = math::cumulativeIntegrate( { 2. }, constant, f );
        REQUIRE( 1 == single.size() );
        CHECK_THAT( 0., WithinRel( single[0] ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "a single lin-lin table with a jump" ) {

    InterpolationTable< double > f( { 1., 2., 2., 3., 4. }, { 4., 3., 4., 3., 2. } );

    WHEN( "the grid is the table grid" ) {

      THEN( "the cumulative integral is calculated correctly" ) {

        auto result = math::cumulativeIntegrate( { 1., 2., 2., 3., 4. }, constant, f );
        REQUIRE( 5 == result.size() );
        CHECK_THAT( 0. , WithinRel( result[0] ) );
        CHECK_THAT( 3.5, WithinRel( result[1] ) );
        CHECK_THAT( 3.5, WithinRel( result[2] ) );
        CHECK_THAT( 7. , WithinRel( result[3] ) );
        CHECK_THAT( 9.5, WithinRel( result[4] ) );
      } // THEN
    } // WHEN

    WHEN( "the grid has a single point at the jump" ) {

      THEN( "the cumulative integral is calculated correctly" ) {

        auto result = math::cumulativeIntegrate( { 1., 2., 3., 4. }, constant, f );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 0. , WithinRel( result[0] ) );
        CHECK_THAT( 3.5, WithinRel( result[1] ) );
        CHECK_THAT( 7. , WithinRel( result[2] ) );
        CHECK_THAT( 9.5, WithinRel( result[3] ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "two tables" ) {

    InterpolationTable< double > f( { 1., 2., 3., 4. }, { 4., 3., 2., 1. } );
    InterpolationTable< double > g( { 1., 2., 3., 4. }, { 1., 2., 3., 4. } );

    WHEN( "the cumulative integral of f(x) g(x) is calculated" ) {

      std::vector< double > grid = { 1., 2., 3., 4. };

      THEN( "the results are correct" ) {

        auto result = math::cumulativeIntegrate( grid, constant, f, g );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 0.      , WithinRel( result[0] ) );
        CHECK_THAT( 31. / 6., WithinRel( result[1] ) );
        CHECK_THAT( 34. / 3., WithinRel( result[2] ) );
        CHECK_THAT( 33. / 2., WithinRel( result[3] ) );

        result = math::cumulativeIntegrate( grid, constant, g, f );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 0.      , WithinRel( result[0] ) );
        CHECK_THAT( 31. / 6., WithinRel( result[1] ) );
        CHECK_THAT( 34. / 3., WithinRel( result[2] ) );
        CHECK_THAT( 33. / 2., WithinRel( result[3] ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "three and four tables" ) {

    InterpolationTable< double > f( { 1., 2., 3., 4. }, { 4., 3., 2., 1. } );

    std::vector< double > grid = { 1., 2., 3., 4. };

    WHEN( "the cumulative integral of f(x) * f(x) * f(x) is calculated" ) {

      THEN( "the results are correct" ) {

        auto result = math::cumulativeIntegrate( grid, constant, f, f, f );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 0.         , WithinRel( result[0] ) );
        CHECK_THAT( 175. / 4.  , WithinRel( result[1] ) );
        CHECK_THAT( 60.        , WithinRel( result[2] ) );
        CHECK_THAT( 255. / 4.  , WithinRel( result[3] ) );
      } // THEN
    } // WHEN

    WHEN( "the cumulative integral of f(x) * f(x) * f(x) * f(x) is calculated" ) {

      THEN( "the results are correct" ) {

        auto result = math::cumulativeIntegrate( grid, constant, f, f, f, f );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 0.           , WithinRel( result[0] ) );
        CHECK_THAT( 781. / 5.    , WithinRel( result[1] ) );
        CHECK_THAT( 992. / 5.    , WithinRel( result[2] ) );
        CHECK_THAT( 1023. / 5.   , WithinRel( result[3] ) );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO
