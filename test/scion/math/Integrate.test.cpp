// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "scion/math/Integrate.hpp"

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

SCENARIO( "Integrate" ) {

  ConstantWeightFunction constant( 1. );
  MeanWeightFunction mean;

  GIVEN( "no tables" ) {

    WHEN( "the boundaries are given" ) {

      THEN( "the group integrals of the weight function are calculated" ) {

        auto result = math::integrate( { 1., 2., 3., 4. }, constant );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 1., WithinRel( result[0] ) );
        CHECK_THAT( 1., WithinRel( result[1] ) );
        CHECK_THAT( 1., WithinRel( result[2] ) );

        result = math::integrate( { 1., 2., 3., 4. }, mean );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 1.5, WithinRel( result[0] ) );
        CHECK_THAT( 2.5, WithinRel( result[1] ) );
        CHECK_THAT( 3.5, WithinRel( result[2] ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "a single lin-lin table without jumps" ) {

    // f(x) = 5 - x on [1,4]
    InterpolationTable< double > f( { 1., 2., 3., 4. }, { 4., 3., 2., 1. } );

    WHEN( "the boundaries are the table grid" ) {

      THEN( "the group integrals are calculated correctly" ) {

        auto result = math::integrate( { 1., 2., 3., 4. }, constant, f );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 3.5, WithinRel( result[0] ) );
        CHECK_THAT( 2.5, WithinRel( result[1] ) );
        CHECK_THAT( 1.5, WithinRel( result[2] ) );
      } // THEN
    } // WHEN

    WHEN( "the boundaries extend beyond the table and have points inside panels" ) {

      std::vector< double > boundaries = { 0., 1., 1.5, 2.5, 4., 5. };

      THEN( "groups outside the domain are zero" ) {

        auto result = math::integrate( boundaries, constant, f );
        REQUIRE( 5 == result.size() );
        CHECK_THAT( 0.   , WithinRel( result[0] ) );
        CHECK_THAT( 1.875, WithinRel( result[1] ) );
        CHECK_THAT( 3.   , WithinRel( result[2] ) );
        CHECK_THAT( 2.625, WithinRel( result[3] ) );
        CHECK_THAT( 0.   , WithinRel( result[4] ) );
      } // THEN
    } // WHEN

    WHEN( "the boundaries contain duplicate values" ) {

      THEN( "the zero width groups have a zero integral" ) {

        // duplicates in the interior of the boundaries
        auto result = math::integrate( { 1., 2., 2., 3., 3., 3., 4. }, constant, f );
        REQUIRE( 6 == result.size() );
        CHECK_THAT( 3.5, WithinRel( result[0] ) );
        CHECK_THAT( 0. , WithinRel( result[1] ) );
        CHECK_THAT( 2.5, WithinRel( result[2] ) );
        CHECK_THAT( 0. , WithinRel( result[3] ) );
        CHECK_THAT( 0. , WithinRel( result[4] ) );
        CHECK_THAT( 1.5, WithinRel( result[5] ) );

        // duplicate at the beginning of the boundaries
        result = math::integrate( { 1., 1., 2., 4. }, constant, f );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 0. , WithinRel( result[0] ) );
        CHECK_THAT( 3.5, WithinRel( result[1] ) );
        CHECK_THAT( 4. , WithinRel( result[2] ) );

        // duplicate at the end of the boundaries
        result = math::integrate( { 1., 4., 4. }, constant, f );
        REQUIRE( 2 == result.size() );
        CHECK_THAT( 7.5, WithinRel( result[0] ) );
        CHECK_THAT( 0. , WithinRel( result[1] ) );

        // duplicate beyond the end of the table
        result = math::integrate( { 1., 2.5, 5., 5. }, constant, f );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 4.875, WithinRel( result[0] ) );
        CHECK_THAT( 2.625, WithinRel( result[1] ) );
        CHECK_THAT( 0.   , WithinRel( result[2] ) );
      } // THEN
    } // WHEN

    WHEN( "the boundaries do not overlap with the table" ) {

      THEN( "all values are zero" ) {

        auto result = math::integrate( { 5., 6., 7. }, constant, f );
        REQUIRE( 2 == result.size() );
        CHECK_THAT( 0., WithinRel( result[0] ) );
        CHECK_THAT( 0., WithinRel( result[1] ) );

        result = math::integrate( { -1., 0., 0.5 }, constant, f );
        REQUIRE( 2 == result.size() );
        CHECK_THAT( 0., WithinRel( result[0] ) );
        CHECK_THAT( 0., WithinRel( result[1] ) );
      } // THEN
    } // WHEN

    WHEN( "the boundaries define a single zero width group" ) {

      THEN( "the result has a single zero value" ) {

        auto result = math::integrate( { 2., 2. }, constant, f );
        REQUIRE( 1 == result.size() );
        CHECK_THAT( 0., WithinRel( result[0] ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "a single lin-lin table with a jump" ) {

    InterpolationTable< double > f( { 1., 2., 2., 3., 4. }, { 4., 3., 4., 3., 2. } );

    WHEN( "the boundaries are the table grid" ) {

      THEN( "the group integrals are calculated correctly" ) {

        auto result = math::integrate( { 1., 2., 2., 3., 4. }, constant, f );
        REQUIRE( 4 == result.size() );
        CHECK_THAT( 3.5, WithinRel( result[0] ) );
        CHECK_THAT( 0. , WithinRel( result[1] ) );
        CHECK_THAT( 3.5, WithinRel( result[2] ) );
        CHECK_THAT( 2.5, WithinRel( result[3] ) );
      } // THEN
    } // WHEN

    WHEN( "the boundaries have a single point at the jump" ) {

      THEN( "the group integrals are calculated correctly" ) {

        auto result = math::integrate( { 1., 2., 3., 4. }, constant, f );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 3.5, WithinRel( result[0] ) );
        CHECK_THAT( 3.5, WithinRel( result[1] ) );
        CHECK_THAT( 2.5, WithinRel( result[2] ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "two tables" ) {

    InterpolationTable< double > f( { 1., 2., 3., 4. }, { 4., 3., 2., 1. } );
    InterpolationTable< double > g( { 1., 2., 3., 4. }, { 1., 2., 3., 4. } );

    WHEN( "the group integrals of f(x) g(x) are calculated" ) {

      std::vector< double > boundaries = { 1., 2., 3., 4. };

      THEN( "the results are correct" ) {

        auto result = math::integrate( boundaries, constant, f, g );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 31. / 6., WithinRel( result[0] ) );
        CHECK_THAT( 37. / 6., WithinRel( result[1] ) );
        CHECK_THAT( 31. / 6., WithinRel( result[2] ) );

        result = math::integrate( boundaries, constant, g, f );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 31. / 6., WithinRel( result[0] ) );
        CHECK_THAT( 37. / 6., WithinRel( result[1] ) );
        CHECK_THAT( 31. / 6., WithinRel( result[2] ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "three and four tables" ) {

    InterpolationTable< double > f( { 1., 2., 3., 4. }, { 4., 3., 2., 1. } );

    std::vector< double > boundaries = { 1., 2., 3., 4. };

    WHEN( "the group integrals of f(x) * f(x) * f(x) are calculated" ) {

      THEN( "the results are correct" ) {

        auto result = math::integrate( boundaries, constant, f, f, f );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 175. / 4., WithinRel( result[0] ) );
        CHECK_THAT(  65. / 4., WithinRel( result[1] ) );
        CHECK_THAT(  15. / 4., WithinRel( result[2] ) );
      } // THEN
    } // WHEN

    WHEN( "the group integrals of f(x) * f(x) * f(x) * f(x) are calculated" ) {

      THEN( "the results are correct" ) {

        auto result = math::integrate( boundaries, constant, f, f, f, f );
        REQUIRE( 3 == result.size() );
        CHECK_THAT( 781. / 5., WithinRel( result[0] ) );
        CHECK_THAT( 211. / 5., WithinRel( result[1] ) );
        CHECK_THAT(  31. / 5., WithinRel( result[2] ) );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO
