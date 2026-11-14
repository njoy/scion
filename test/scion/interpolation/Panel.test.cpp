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

      interpolation::Panel< interpolation::Histogram, double, double > panel( 1., 4. );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::Histogram
                        == interpolation::Panel< interpolation::Histogram, double, double >::type() );
        CHECK( interpolation::InterpolationType::Histogram == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 1., WithinRel( panel.left() ) );
        CHECK_THAT( 4., WithinRel( panel.right() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        double xLeft = 1.0;
        double xRight = 2.0;

        CHECK_THAT( 1., WithinRel( panel( 1.0, xLeft, xRight ) ) );
        CHECK_THAT( 1., WithinRel( panel( 1.5, xLeft, xRight ) ) );
        CHECK_THAT( 1., WithinRel( panel( 2.0, xLeft, xRight ) ) );
      } // THEN

      THEN( "a subpanel can be extracted" ) {

        double xLeft = 1.0;
        double xRight = 2.0;
        double a = 1.25;
        double b = 1.75;

        auto subpanel = panel.subpanel( a, b, xLeft, xRight );
        CHECK_THAT( 1., WithinRel( subpanel.left() ) );
        CHECK_THAT( 1., WithinRel( subpanel.right() ) );
        CHECK_THAT( panel( 1.5, xLeft, xRight ), WithinRel( subpanel( 1.5, a, b) ) );

        subpanel = panel.subpanel( xLeft, xRight, xLeft, xRight );
        CHECK_THAT( 1., WithinRel( subpanel.left() ) );
        CHECK_THAT( 4., WithinRel( subpanel.right() ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "LinearLinear panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::LinearLinear, double, double > panel( 1., 4. );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::LinearLinear
                        == interpolation::Panel< interpolation::LinearLinear, double, double >::type() );
        CHECK( interpolation::InterpolationType::LinearLinear == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 1., WithinRel( panel.left() ) );
        CHECK_THAT( 4., WithinRel( panel.right() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        double xLeft = 1.0;
        double xRight = 2.0;

        CHECK_THAT( 1.0, WithinRel( panel( 1.0, xLeft, xRight ) ) );
        CHECK_THAT( 2.5, WithinRel( panel( 1.5, xLeft, xRight ) ) );
        CHECK_THAT( 4.0, WithinRel( panel( 2.0, xLeft, xRight ) ) );
      } // THEN

      THEN( "a subpanel can be extracted" ) {

        double xLeft = 1.0;
        double xRight = 2.0;
        double a = 1.25;
        double b = 1.75;

        auto subpanel = panel.subpanel( a, b, xLeft, xRight );
        CHECK_THAT( 1.75, WithinRel( subpanel.left() ) );
        CHECK_THAT( 3.25, WithinRel( subpanel.right() ) );
        CHECK_THAT( panel( 1.5, xLeft, xRight ), WithinRel( subpanel( 1.5, a, b) ) );

        subpanel = panel.subpanel( xLeft, xRight, xLeft, xRight );
        CHECK_THAT( 1., WithinRel( subpanel.left() ) );
        CHECK_THAT( 4., WithinRel( subpanel.right() ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "LinearLogarithmic panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::LinearLogarithmic, double, double > panel( 1., 4. );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::LinearLog
                        == interpolation::Panel< interpolation::LinearLogarithmic, double, double >::type() );
        CHECK( interpolation::InterpolationType::LinearLog == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 1., WithinRel( panel.left() ) );
        CHECK_THAT( 4., WithinRel( panel.right() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        double xLeft = 1.0;
        double xRight = 2.0;

        CHECK_THAT( 1.0             , WithinRel( panel( 1.0, xLeft, xRight ) ) );
        CHECK_THAT( 2.75488750216347, WithinRel( panel( 1.5, xLeft, xRight ) ) );
        CHECK_THAT( 4.0             , WithinRel( panel( 2.0, xLeft, xRight ) ) );
      } // THEN

      THEN( "a subpanel can be extracted" ) {

        double xLeft = 1.0;
        double xRight = 2.0;
        double a = 1.25;
        double b = 1.75;

        auto subpanel = panel.subpanel( a, b, xLeft, xRight );
        CHECK_THAT( 1.965784284662087, WithinRel( subpanel.left() ) );
        CHECK_THAT( 3.422064766172813, WithinRel( subpanel.right() ) );
        CHECK_THAT( panel( 1.5, xLeft, xRight ), WithinRel( subpanel( 1.5, a, b) ) );

        subpanel = panel.subpanel( xLeft, xRight, xLeft, xRight );
        CHECK_THAT( 1., WithinRel( subpanel.left() ) );
        CHECK_THAT( 4., WithinRel( subpanel.right() ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "LogarithmicLinear panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::LogarithmicLinear, double, double > panel( 1., 4. );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::LogLinear
                        == interpolation::Panel< interpolation::LogarithmicLinear, double, double >::type() );
        CHECK( interpolation::InterpolationType::LogLinear == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 1., WithinRel( panel.left() ) );
        CHECK_THAT( 4., WithinRel( panel.right() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        double xLeft = 1.0;
        double xRight = 2.0;

        CHECK_THAT( 1.0, WithinRel( panel( 1.0, xLeft, xRight ) ) );
        CHECK_THAT( 2.0, WithinRel( panel( 1.5, xLeft, xRight ) ) );
        CHECK_THAT( 4.0, WithinRel( panel( 2.0, xLeft, xRight ) ) );
      } // THEN

      THEN( "a subpanel can be extracted" ) {

        double xLeft = 1.0;
        double xRight = 2.0;
        double a = 1.25;
        double b = 1.75;

        auto subpanel = panel.subpanel( a, b, xLeft, xRight );
        CHECK_THAT( 1.414213562373095, WithinRel( subpanel.left() ) );
        CHECK_THAT( 2.828427124746190, WithinRel( subpanel.right() ) );
        CHECK_THAT( panel( 1.5, xLeft, xRight ), WithinRel( subpanel( 1.5, a, b) ) );

        subpanel = panel.subpanel( xLeft, xRight, xLeft, xRight );
        CHECK_THAT( 1., WithinRel( subpanel.left() ) );
        CHECK_THAT( 4., WithinRel( subpanel.right() ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "LogarithmicLogarithmic panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::LogarithmicLogarithmic, double, double > panel( 1., 4. );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::LogLog
                        == interpolation::Panel< interpolation::LogarithmicLogarithmic, double, double >::type() );
        CHECK( interpolation::InterpolationType::LogLog == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 1., WithinRel( panel.left() ) );
        CHECK_THAT( 4., WithinRel( panel.right() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        double xLeft = 1.0;
        double xRight = 2.0;

        CHECK_THAT( 1.0 , WithinRel( panel( 1.0, xLeft, xRight ) ) );
        CHECK_THAT( 2.25, WithinRel( panel( 1.5, xLeft, xRight ) ) );
        CHECK_THAT( 4.0 , WithinRel( panel( 2.0, xLeft, xRight ) ) );
      } // THEN

      THEN( "a subpanel can be extracted" ) {

        double xLeft = 1.0;
        double xRight = 2.0;
        double a = 1.25;
        double b = 1.75;

        auto subpanel = panel.subpanel( a, b, xLeft, xRight );
        CHECK_THAT( 1.5625, WithinRel( subpanel.left() ) );
        CHECK_THAT( 3.0625, WithinRel( subpanel.right() ) );
        CHECK_THAT( panel( 1.5, xLeft, xRight ), WithinRel( subpanel( 1.5, a, b) ) );

        subpanel = panel.subpanel( xLeft, xRight, xLeft, xRight );
        CHECK_THAT( 1., WithinRel( subpanel.left() ) );
        CHECK_THAT( 4., WithinRel( subpanel.right() ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "CoulombPenetrability panel object" ) {

    WHEN( "interpolating an x,y interval" ) {

      interpolation::Panel< interpolation::CoulombPenetrability, double, double > panel( 10., 30., 0.3 );

      THEN( "the interpolator has a type that is a compile constant" ) {

        STATIC_REQUIRE( interpolation::InterpolationType::CoulombPenetrability
                        == interpolation::Panel< interpolation::CoulombPenetrability, double, double >::type() );
        CHECK( interpolation::InterpolationType::CoulombPenetrability == panel.type() );
      }

      THEN( "a panel can be constructed and members can be tested" ) {

        CHECK_THAT( 10., WithinRel( panel.left() ) );
        CHECK_THAT( 30., WithinRel( panel.right() ) );
        CHECK_THAT( 0.3, WithinRel( panel.threshold() ) );
      } // THEN

      THEN( "the interpolation is performed correctly" ) {

        double xLeft = 2.0;
        double xRight = 7.0;

        CHECK_THAT( 10.0              , WithinRel( panel( 2.0, xLeft, xRight ) ) );
        CHECK_THAT( 26.437218001252052, WithinRel( panel( 5.0, xLeft, xRight ) ) );
        CHECK_THAT( 30.0              , WithinRel( panel( 7.0, xLeft, xRight ) ) );
      } // THEN

      THEN( "a subpanel can be extracted" ) {

        double xLeft = 2.0;
        double xRight = 7.0;
        double a = 3.;
        double b = 5.5;

        auto subpanel = panel.subpanel( a, b, xLeft, xRight );
        CHECK_THAT( 17.735176446201578, WithinRel( subpanel.left() ) );
        CHECK_THAT( 27.658122472732494, WithinRel( subpanel.right() ) );
        CHECK_THAT( 0.3, WithinRel( subpanel.threshold() ) );
        CHECK_THAT( panel( 4.5, xLeft, xRight ), WithinRel( subpanel( 4.5, a, b) ) );

        subpanel = panel.subpanel( xLeft, xRight, xLeft, xRight );
        CHECK_THAT( 10., WithinRel( subpanel.left() ) );
        CHECK_THAT( 30., WithinRel( subpanel.right() ) );
        CHECK_THAT( 0.3, WithinRel( subpanel.threshold() ) );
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
