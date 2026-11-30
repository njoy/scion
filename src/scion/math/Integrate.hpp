#ifndef NJOY_SCION_MATH_INTEGRATE
#define NJOY_SCION_MATH_INTEGRATE

// system includes
#include <algorithm>
#include <cassert>
#include <variant>
#include <vector>

// other includes
#include "scion/math/PanelCursor.hpp"
#include "scion/verification/ranges.hpp"

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief Integrator object to calculate the integral of
   *         w(x) * f(x) * ... * g(x) between user defined boundaries
   */
  class Integrate {

    /* type aliases */

    template < typename Weight, typename... Tables >
    using IntegralType = decltype( ( ( std::declval< typename Weight::XType >()
                                       * std::declval< typename Weight::YType >() )
                                     * ... * std::declval< typename Tables::YType >() ) );

    /* auxiliary functions */

    /**
     *  @brief Retrieve the interpolation region that contains the requested x value
     *
     *  @param table   the table
     *  @param x       the x value
     */
    template < typename Table, typename X = typename Table::XType >
    static const auto& region( const Table& table, const X& x ) {

      std::size_t index = 0;

      if ( table.numberRegions() > 1 ) {

        // get the table that has to interpolate on this value
        auto compare = [&] ( const X& value, std::size_t boundary ) {

          return value < table.x()[boundary];
        };
        auto bIter = std::upper_bound( table.boundaries().begin(),
                                       table.boundaries().end(), x, compare );
        if ( table.boundaries().end() == bIter ) {

          --bIter;
        }
        index = std::distance( table.boundaries().begin(), bIter );
      }

      return table.tables()[index];
    }

    /**
     *  @brief Integral over panels between lower and end
     *
     *  @param boundaries   the boundaries (at least 2 should be given)
     *  @param result       the grouped integrals
     *  @param lower        the lower limit of the integral
     *  @param end          the upper limit of the panels
     *  @param group        the index of the current group
     *  @param weight       the weight function
     *  @param cursors      the current panel cursors
     */
    template < typename Weight, typename I, typename... Regions >
    static void walk( const std::vector< typename Weight::XType >& boundaries,
                      std::vector< I >& result,
                      typename Weight::XType& lower, const typename Weight::XType& end,
                      std::size_t& group,
                      const Weight& weight,
                      PanelCursor< Regions >... cursors ) {

      while ( lower < end ) {

        //! @todo verify performance and optimise if need be
        const typename Weight::XType upper = std::min( { end, boundaries[ group + 1 ], cursors.upper()... } );

        result[ group ] += weight.integral( lower, upper, cursors.panel()... );
        lower = upper;

        while ( ( group + 1 < result.size() ) && ( boundaries[ group + 1 ] <= lower ) ) {

          ++group;
        }
        ( cursors.advance( lower ), ... );
      }
    }

  public:

    /**
     *  @brief Calculate the integral of w(x) * f(x) * ... * g(x) over a
     *         set of group boundaries
     *
     *  @param weight       the weight function
     *  @param boundaries   the boundaries (at least 2 should be given)
     *  @param tables       the tables used in the integration
     */
    template < typename Weight, typename... Tables >
    std::vector< IntegralType< Weight, Tables... > >
    operator()( const std::vector< typename Weight::XType >& boundaries,
                const Weight& weight, const Tables&... tables ) const {

      assert( verification::isAtLeastOfSize( boundaries, 2 ) &&
              verification::isSorted( boundaries ) );

      using X = typename Weight::XType;
      using I = IntegralType< Weight, Tables... >;

      std::vector< I > result( boundaries.size() - 1, I( 0 ) );

      X lower = std::max( { boundaries.front(), tables.lowerLimit()... } );
      const X upper = std::min( { boundaries.back(), tables.upperLimit()... } );

      if ( lower < upper ) {

        auto iter = std::upper_bound( std::next( boundaries.begin() ), boundaries.end(), lower );
        std::size_t group = std::distance( boundaries.begin(), iter ) - 1;

        auto apply_walk = [&] ( const auto&... regions ) {

          const X end = std::min( { upper, regions.x().back()... } );
          walk( boundaries, result, lower, end, group, weight, PanelCursor( regions, lower )... );
        };

        while ( lower < upper ) {

          std::visit( apply_walk, region( tables, lower )... );
        }
      }

      return result;
    }

    /**
     *  @brief Calculate the integral of w(x) * f(x) * ... * g(x) over the
     *         intersecting domain of the tables
     *
     *  @param weight       the weight function
     *  @param table        the first table used in the integration
     *  @param tables       the other tables used in the integration
     */
    template < typename Weight, typename Table, typename... Tables >
    IntegralType< Weight, Table, Tables... >
    operator()( const Weight& weight, const Table& table, const Tables&... tables ) const {

      using X = typename Weight::XType;

      std::vector< X > domain( { std::max( { table.lowerLimit(), tables.lowerLimit()... } ),
                                 std::min( { table.upperLimit(), tables.upperLimit()... } ) } );

      return this->operator()( domain, weight, table, tables... )[0];
    }
  };

  inline constexpr Integrate integrate{};

} // math namespace
} // scion namespace
} // njoy namespace

#endif
