pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

GenericListView {
    id: calcHistoryView
    property var cmdModel: null
    model: cmdModel
    listModel: cmdModel
    autoWireModel: true
    selectFirstOnReset: cmdModel ? cmdModel.selectFirstOnReset : true

    emptyTitle: cmdModel && cmdModel.emptyTitle || qsTr("No results")
    emptyDescription: (cmdModel && cmdModel.emptyDescription) || ""
    emptyIcon: cmdModel?.emptyIcon?.valid ? cmdModel.emptyIcon : Img.icon(BuiltinIcon.MagnifyingGlass).withFillColor(Theme.foreground)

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
        required property var itemAccessory
        required property bool isCalculator
        required property string calcQuestion
        required property string calcQuestionUnit
        required property string calcAnswer
        required property string calcAnswerUnit

        sourceComponent: {
            if (isSection)
                return sectionComponent;
            if (isCalculator)
                return calculatorComponent;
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
                selected: calcHistoryView.currentIndex === delegateLoader.index
                onClicked: calcHistoryView.currentIndex = delegateLoader.index
                onHoverSelected: calcHistoryView.currentIndex = delegateLoader.index
                onActivated: calcHistoryView.itemActivated(delegateLoader.index)
            }
        }

        Component {
            id: itemComponent
            ListItemDelegate {
                width: delegateLoader.width
                itemTitle: delegateLoader.title
                itemSubtitle: delegateLoader.subtitle
                itemIconSource: delegateLoader.iconSource
                itemAlias: ""
                itemIsActive: false
                itemAccessory: delegateLoader.itemAccessory
                quickAccessIndex: delegateLoader.quickAccessIndex
                selected: calcHistoryView.currentIndex === delegateLoader.index
                onClicked: calcHistoryView.currentIndex = delegateLoader.index
                onHoverSelected: calcHistoryView.currentIndex = delegateLoader.index
                onActivated: calcHistoryView.itemActivated(delegateLoader.index)
            }
        }
    }
}
