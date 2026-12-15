pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

GenericListView {
    id: searchListView
    required property var cmdModel
    model: cmdModel
    listModel: cmdModel
    autoWireModel: true
    selectFirstOnReset: cmdModel.selectFirstOnReset
    suppressEmpty: Launcher.isLoading

    delegate: Loader {
        id: delegateLoader
        width: ListView.view.width

        required property int index
        required property bool isSection
        required property bool isSelectable
        required property int quickAccessIndex
        required property string sectionName
        required property string title
        required property string subtitle
        required property string iconSource
        required property string alias
        required property var shortcutTokens
        required property bool isActive
        required property string accessoryText
        required property string accessoryColor
        required property bool isCalculator
        required property string calcQuestion
        required property string calcQuestionUnit
        required property string calcAnswer
        required property string calcAnswerUnit
        required property bool isFile
        required property bool isColor
        required property string colorValue
        required property string colorNotation
        required property bool isDraggable

        sourceComponent: {
            if (isSection)
                return sectionComponent;
            if (isCalculator)
                return calculatorComponent;
            if (isColor)
                return colorComponent;
            return itemComponent;
        }

        Component {
            id: sectionComponent
            SectionHeader {
                width: delegateLoader.width
                text: delegateLoader.sectionName
            }
        }

        Component {
            id: calculatorComponent
            CalculatorResultDelegate {
                width: delegateLoader.width
                calcQuestion: delegateLoader.calcQuestion
                calcQuestionUnit: delegateLoader.calcQuestionUnit
                calcAnswer: delegateLoader.calcAnswer
                calcAnswerUnit: delegateLoader.calcAnswerUnit
                quickAccessIndex: delegateLoader.quickAccessIndex
                selected: searchListView.currentIndex === delegateLoader.index && Launcher.widgets.selectedIndex < 0
                onClicked: {
                    Launcher.widgets?.clearSelection();
                    searchListView.currentIndex = delegateLoader.index;
                }
                onActivated: searchListView.itemActivated(delegateLoader.index)
            }
        }

        Component {
            id: colorComponent
            ColorResultDelegate {
                width: delegateLoader.width
                colorInput: delegateLoader.title
                colorValue: delegateLoader.colorValue
                colorNotation: delegateLoader.colorNotation
                quickAccessIndex: delegateLoader.quickAccessIndex
                selected: searchListView.currentIndex === delegateLoader.index
                onClicked: searchListView.currentIndex = delegateLoader.index
                onActivated: searchListView.itemActivated(delegateLoader.index)
            }
        }

        Component {
            id: itemComponent
            ListItemDelegate {
                width: delegateLoader.width
                itemTitle: delegateLoader.title
                itemSubtitle: delegateLoader.subtitle
                itemIconSource: delegateLoader.iconSource
                itemAlias: delegateLoader.alias
                itemShortcutTokens: delegateLoader.shortcutTokens
                itemIsActive: delegateLoader.isActive
                itemAccessory: delegateLoader.accessoryText
                itemAccessoryColor: delegateLoader.accessoryColor
                quickAccessIndex: delegateLoader.quickAccessIndex
                selected: searchListView.currentIndex === delegateLoader.index && Launcher.widgets.selectedIndex < 0
                draggable: delegateLoader.isDraggable
                onClicked: {
                    Launcher.widgets?.clearSelection();
                    searchListView.currentIndex = delegateLoader.index;
                }
                onActivated: searchListView.itemActivated(delegateLoader.index)
                onDragRequested: function (source) {
                    searchListView.currentIndex = delegateLoader.index;
                    searchListView.cmdModel.startDrag(delegateLoader.index, source);
                }
            }
        }
    }
}
