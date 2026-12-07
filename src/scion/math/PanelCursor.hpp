#ifndef NJOY_SCION_MATH_PANELCURSOR
#define NJOY_SCION_MATH_PANELCURSOR

// system includes
#include <algorithm>
#include <iterator>
#include <utility>

// other includes

namespace njoy {
namespace scion {
namespace math {

  /**
   *  @class
   *  @brief A forward-only cursor over the panels of a single region table
   */
  template < typename Region >
  class PanelCursor {

  public:

    /* type aliases */

    using X = typename Region::XType;
    using Panel = typename Region::PanelType;

  private:

    /* fields */

    const Region& region_;

    std::size_t index_;   // the current index
    Panel panel_;         // the current panel

    /* auxiliary function */

    static std::size_t findPanel( const Region& region, const X& x ) {

      auto begin = std::next( region.x().begin() );
      auto iter = std::upper_bound( begin, region.x().end(), x );

      return std::min( static_cast< std::size_t >( std::distance( begin, iter ) ),
                       region.numberPanels() - 1 );
    }

  public:

    /* constructor */

    /**
     *  @brief Constructor
     *
     *  @param[in] region   the single interpolation region table
     *  @param[in] x        the starting x value
     */
    PanelCursor( const Region& region, const X& x ) :
        region_( region ),
        index_( findPanel( region, x ) ),
        panel_( region.panel( index_ ) ) {}

    /* methods */

    /**
     *  @brief Return the current region
     */
    const Region& region() const noexcept {

      return this->region_;
    }

    /**
     *  @brief Return the current index
     */
    std::size_t index() const noexcept {

      return this->index_;
    }

    /**
     *  @brief Return the upper x value of the current panel
     */
    decltype(auto) upper() const noexcept {

      return this->region().x()[ this->index() + 1 ];
    }

    /**
     *  @brief Return the current panel
     */
    const Panel& panel() const noexcept {

      return this->panel_;
    }

    /**
     *  @brief Advance to the panel that contains x
     *
     *  @param[in] x   the x value
     */
    void advance( const X& x ) {

      const std::size_t last = this->region().numberPanels() - 1;
      const std::size_t previous = this->index();
      while ( ( this->index() < last ) && ( this->upper() <= x ) ) {

        ++this->index_;
      }

      if ( this->index() != previous ) {

        this->panel_ = this->region().panel( this->index() );
      }
    }
  };

} // math namespace
} // scion namespace
} // njoy namespace

#endif
