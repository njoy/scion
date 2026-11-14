// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "scion/interpolation/Panel.hpp"
#include "scion/interpolation/Histogram.hpp"
#include "scion/interpolation/LinearLinear.hpp"
#include "scion/interpolation/LinearLogarithmic.hpp"
#include "scion/interpolation/LogarithmicLinear.hpp"
#include "scion/interpolation/LogarithmicLogarithmic.hpp"
#include "scion/interpolation/CoulombPenetrability.hpp"

// other includes

// convenience typedefs
using namespace njoy::scion;

SCENARIO( "Panel" ) {

  GIVEN( "Histogram panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::Histogram, double, double > panel( 1., 2., 1., 4. );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::Histogram
                        == interpolation::Panel< interpolation::Histogram, double, double >::type() );
        CHECK( interpolation::InterpolationType::Histogram == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 1., WithinRel( panel.xLeft() ) );
        CHECK_THAT( 2., WithinRel( panel.xRight() ) );
        CHECK_THAT( 1., WithinRel( panel.yLeft() ) );
        CHECK_THAT( 4., WithinRel( panel.yRight() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        CHECK( 1. == panel( 1.0 ) );
        CHECK( 1. == panel( 2.0 ) );
        CHECK_THAT( 1., WithinRel( panel( 1. + 1e-15 ) ) );
        CHECK_THAT( 1., WithinRel( panel( 1.5 ) ) );
        CHECK_THAT( 1., WithinRel( panel( 2. - 1e-15 ) ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "LinearLinear panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::LinearLinear, double, double > panel( 1., 2., 1., 4. );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::LinearLinear
                        == interpolation::Panel< interpolation::LinearLinear, double, double >::type() );
        CHECK( interpolation::InterpolationType::LinearLinear == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 1., WithinRel( panel.xLeft() ) );
        CHECK_THAT( 2., WithinRel( panel.xRight() ) );
        CHECK_THAT( 1., WithinRel( panel.yLeft() ) );
        CHECK_THAT( 4., WithinRel( panel.yRight() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        CHECK( 1.0 == panel( 1.0 ) );
        CHECK( 4.0 == panel( 2.0 ) );
        CHECK_THAT( 1.0, WithinRel( panel( 1.0 + 1e-15 ) ) );
        CHECK_THAT( 2.5, WithinRel( panel( 1.5 ) ) );
        CHECK_THAT( 4.0, WithinRel( panel( 2.0 - 1e-15 ) ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "LinearLogarithmic panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::LinearLogarithmic, double, double > panel( 1., 2., 1., 4. );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::LinearLog
                        == interpolation::Panel< interpolation::LinearLogarithmic, double, double >::type() );
        CHECK( interpolation::InterpolationType::LinearLog == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 1., WithinRel( panel.xLeft() ) );
        CHECK_THAT( 2., WithinRel( panel.xRight() ) );
        CHECK_THAT( 1., WithinRel( panel.yLeft() ) );
        CHECK_THAT( 4., WithinRel( panel.yRight() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        CHECK( 1.0 == panel( 1.0 ) );
        CHECK( 4.0 == panel( 2.0 ) );
        CHECK_THAT( 1.0, WithinRel( panel( 1.0 + 1e-15 ) ) );
        CHECK_THAT( 2.75488750216347, WithinRel( panel( 1.5 ) ) );
        CHECK_THAT( 4.0, WithinRel( panel( 2.0 - 1e-15 ) ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "LogarithmicLinear panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::LogarithmicLinear, double, double > panel( 1., 2., 1., 4. );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::LogLinear
                        == interpolation::Panel< interpolation::LogarithmicLinear, double, double >::type() );
        CHECK( interpolation::InterpolationType::LogLinear == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 1., WithinRel( panel.xLeft() ) );
        CHECK_THAT( 2., WithinRel( panel.xRight() ) );
        CHECK_THAT( 1., WithinRel( panel.yLeft() ) );
        CHECK_THAT( 4., WithinRel( panel.yRight() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        CHECK( 1.0 == panel( 1.0 ) );
        CHECK( 4.0 == panel( 2.0 ) );
        CHECK_THAT( 1.0, WithinRel( panel( 1.0 + 1e-15 ) ) );
        CHECK_THAT( 2.0, WithinRel( panel( 1.5 ) ) );
        CHECK_THAT( 4.0, WithinRel( panel( 2.0 - 1e-15 ) ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "LogarithmicLogarithmic panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::LogarithmicLogarithmic, double, double > panel( 1., 2., 1., 4. );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::LogLog
                        == interpolation::Panel< interpolation::LogarithmicLogarithmic, double, double >::type() );
        CHECK( interpolation::InterpolationType::LogLog == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 1., WithinRel( panel.xLeft() ) );
        CHECK_THAT( 2., WithinRel( panel.xRight() ) );
        CHECK_THAT( 1., WithinRel( panel.yLeft() ) );
        CHECK_THAT( 4., WithinRel( panel.yRight() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        CHECK( 1.0 == panel( 1.0 ) );
        CHECK( 4.0 == panel( 2.0 ) );
        CHECK_THAT( 1.0, WithinRel( panel( 1.0 + 1e-15 ) ) );
        CHECK_THAT( 2.25, WithinRel( panel( 1.5 ) ) );
        CHECK_THAT( 4.0, WithinRel( panel( 2.0 - 1e-15 ) ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "CoulombPenetrability panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::CoulombPenetrability, double, double > panel( 2., 7., 10., 30., 0.3 );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::CoulombPenetrability
                        == interpolation::Panel< interpolation::CoulombPenetrability, double, double >::type() );
        CHECK( interpolation::InterpolationType::CoulombPenetrability == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 2., WithinRel( panel.xLeft() ) );
        CHECK_THAT( 7., WithinRel( panel.xRight() ) );
        CHECK_THAT( 10., WithinRel( panel.yLeft() ) );
        CHECK_THAT( 30., WithinRel( panel.yRight() ) );
        CHECK_THAT( 0.3, WithinRel( panel.threshold() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        CHECK( 10.0 == panel( 2.0 ) );
        CHECK( 30.0 == panel( 7.0 ) );
        CHECK_THAT( 10.0, WithinRel( panel( 2.0 + 1e-15 ) ) );
        CHECK_THAT( 26.437218001252052, WithinRel( panel( 5.0 ) ) );
        CHECK_THAT( 30.0, WithinRel( panel( 7.0 - 1e-15 ) ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "panel objects" ) {

    WHEN( "comparing on the compile time types" ) {

      THEN( "the order is as expected" ) {

        using HistogramPanel = interpolation::Panel< interpolation::Histogram, double, double >;
        using LinLinPanel = interpolation::Panel< interpolation::LinearLinear, double, double >;
        using LinLogPanel = interpolation::Panel< interpolation::LinearLogarithmic, double, double >;
        using LogLinPanel = interpolation::Panel< interpolation::LogarithmicLinear, double, double >;
        using LogLogPanel = interpolation::Panel< interpolation::LogarithmicLogarithmic, double, double >;
        using CoulombPanel = interpolation::Panel< interpolation::CoulombPenetrability, double, double >;

        STATIC_REQUIRE( HistogramPanel::type() < LinLinPanel::type() );
        STATIC_REQUIRE( LinLinPanel::type() < LinLogPanel::type() );
        STATIC_REQUIRE( LinLogPanel::type() < LogLinPanel::type() );
        STATIC_REQUIRE( LogLinPanel::type() < LogLogPanel::type() );
        STATIC_REQUIRE( LogLogPanel::type() < CoulombPanel::type() );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO
