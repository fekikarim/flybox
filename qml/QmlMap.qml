import QtQuick 2.0
import QtLocation 5.9
import QtPositioning 5.9

Rectangle
{
    id:window

    property double latitude: 51.5072
    property double longitude: 0.1276

    property Component locationmarker: locmarker
    Plugin
    {
        id:googlemapview
        name:"osm"
    }
    Map{
        id:mapview
        anchors.fill: parent
        plugin: googlemapview
        center: QtPositioning.coordinate(latitude, longitude)
        zoomLevel: 10
    }

    function setCenterPosition(lat, longi) {
        mapview.pan(latitude - lat, longitude - longi)
        latitude = lat
        longitude = longi
    }
    function setLocationMarking(lat, longi) {
        var item = locationmarker.createObject(window, {
                                                   coordinate:QtPositioning.coordinate(lat, longi)
                                               })
        mapview.addMapItem(item)
    }
    Component
    {
        id:locmarker
        MapQuickItem
        {
            id:markerImg
            anchorPoint.x: image.width/4
            anchorPoint.y: image.height
            coordinate: position
            sourceItem: Image {
                id: image
                width: 20
                height: 20
                source: "qrc:/icons/map.ico"
            }
        }
    }


}
