// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "scion/math/PanelCursor.hpp"

// other includes
#include <variant>
#include <vector>
#include "utility/IteratorView.hpp"
#include "scion/math/LinearLinearTable.hpp"
#include "scion/math/HistogramTable.hpp"
#include "scion/math/CoulombPenetrabilityTable.hpp"
#include "scion/math/InterpolationTable.hpp"

// convenience typedefs
using namespace njoy::scion;
template < typename X, typename Y = X,
           typename XContainer = std::vector< X >,
           typename YContainer = std::vector< Y > >
using LinearLinearTable = math::LinearLinearTable< X, Y, XContainer, YContainer >;
template < typename X, typename Y = X,
           typename XContainer = std::vector< X >,
           typename YContainer = std::vector< Y > >
using HistogramTable = math::HistogramTable< X, Y, XContainer, YContainer >;
template < typename X, typename Y = X,
           typename XContainer = std::vector< X >,
           typename YContainer = std::vector< Y > >
using CoulombPenetrabilityTable = math::CoulombPenetrabilityTable< X, Y, XContainer, YContainer >;
using InterpolationType = interpolation::InterpolationType;

SCENARIO( "PanelCursor" ) {

  GIVEN( "a region table with 4 panels" ) {

    const std::vector< double > x = { 1., 2., 3., 4. };
    const std::vector< double > y = { 4., 3., 2., 1. };

    LinearLinearTable< double > chunk( x, y );

    WHEN( "a cursor is placed in the region" ) {

      THEN( "the correct panel is selected" ) {

        math::PanelCursor first( chunk, 1. );
        CHECK( 0 == first.index() );
        CHECK( 1. == first.panel().xLeft() );
        CHECK( 2. == first.panel().xRight() );

        math::PanelCursor inside_first( chunk, 1.5 );
        CHECK( 0 == inside_first.index() );
        CHECK( 1. == inside_first.panel().xLeft() );
        CHECK( 2. == inside_first.panel().xRight() );
        CHECK( 4. == inside_first.panel().yLeft() );
        CHECK( 3. == inside_first.panel().yRight() );

        math::PanelCursor second( chunk, 2. );
        CHECK( 1 == second.index() );
        CHECK( 2. == second.panel().xLeft() );
        CHECK( 3. == second.panel().xRight() );

        math::PanelCursor inside_second( chunk, 2.5 );
        CHECK( 1 == inside_second.index() );
        CHECK( 2. == inside_second.panel().xLeft() );
        CHECK( 3. == inside_second.panel().xRight() );
        CHECK( 3. == inside_second.panel().yLeft() );
        CHECK( 2. == inside_second.panel().yRight() );

        math::PanelCursor third( chunk, 3. );
        CHECK( 2 == third.index() );
        CHECK( 3. == third.panel().xLeft() );
        CHECK( 4. == third.panel().xRight() );

        math::PanelCursor inside_third( chunk, 3.5 );
        CHECK( 2 == inside_third.index() );
        CHECK( 3. == inside_third.panel().xLeft() );
        CHECK( 4. == inside_third.panel().xRight() );
        CHECK( 2. == inside_third.panel().yLeft() );
        CHECK( 1. == inside_third.panel().yRight() );

        math::PanelCursor last( chunk, 4. );
        CHECK( 2 == inside_third.index() );
        CHECK( 3. == inside_third.panel().xLeft() );
        CHECK( 4. == inside_third.panel().xRight() );
        CHECK( 2. == inside_third.panel().yLeft() );
        CHECK( 1. == inside_third.panel().yRight() );
      } // THEN
    } // WHEN

    WHEN( "a cursor is advanced" ) {

      THEN( "it goes to the correct panel" ) {

        math::PanelCursor cursor( chunk, 1. );

        cursor.advance( 1.5 );
        CHECK( 0 == cursor.index() );

        cursor.advance( 1.999 );
        CHECK( 0 == cursor.index() );

        cursor.advance( 2. );
        CHECK( 1 == cursor.index() );

        cursor.advance( 2.5 );
        CHECK( 1 == cursor.index() );

        cursor.advance( 3. );
        CHECK( 2 == cursor.index() );

        cursor.advance( 3.5 );
        CHECK( 2 == cursor.index() );

        cursor.advance( 4. );
        CHECK( 2 == cursor.index() );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "a Coulomb penetrability region table" ) {

    const std::vector< double > x = { 2.0, 3.0, 5.0, 7.0 };
    const std::vector< double > y = { 10., 17.735176446201578, 26.437218001252052, 30. };

    CoulombPenetrabilityTable< double > chunk( x, y, 0.3 );

    using Cursor = math::PanelCursor< CoulombPenetrabilityTable< double > >;

    WHEN( "a cursor is placed in the region" ) {

      Cursor cursor( chunk, 4.5 );

      THEN( "the panel carries the threshold and evaluates like the table" ) {

        CHECK( InterpolationType::CoulombPenetrability == cursor.panel().type() );
        CHECK( 3. == cursor.panel().xLeft() );
        CHECK( 5. == cursor.panel().xRight() );
        CHECK_THAT( 0.3, WithinRel( cursor.panel().threshold() ) );
        CHECK_THAT( 24.910475969087816, WithinRel( cursor.panel()( 4.5 ) ) );
        CHECK_THAT( chunk( 4.5 ), WithinRel( cursor.panel()( 4.5 ) ) );
      } // THEN

      THEN( "the threshold is kept when the cursor is advanced" ) {

        cursor.advance( 5. );

        CHECK( 5. == cursor.panel().xLeft() );
        CHECK( 7. == cursor.panel().xRight() );
        CHECK_THAT( 26.437218001252052, WithinRel( cursor.panel().yLeft() ) );
        CHECK_THAT( 0.3, WithinRel( cursor.panel().threshold() ) );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "a region table that uses iterator views" ) {

    using View = njoy::utility::IteratorView< std::vector< double >::const_iterator >;

    const std::vector< double > xvalues = { 1., 2., 3., 4., 6. };
    const std::vector< double > yvalues = { 4., 3., 2., 1., 5. };

    View x = njoy::utility::make_view( xvalues );
    View y = njoy::utility::make_view( yvalues );

    LinearLinearTable< double, double, View, View > chunk( std::move( x ), std::move( y ) );

    WHEN( "a cursor is placed in the region and advanced" ) {

      math::PanelCursor cursor( chunk, 2.5 );

      THEN( "the panels are the same as for a table that uses vectors" ) {

        CHECK( 2. == cursor.panel().xLeft() );
        CHECK( 3. == cursor.panel().xRight() );

        cursor.advance( 4.5 );

        CHECK( 4. == cursor.panel().xLeft() );
        CHECK( 6. == cursor.panel().xRight() );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO