import QtQuick

// defining a model with data for this ListView, this is the view backend, (defined completely in QML anyway as QML ListModel)
// it is an example of using QML-provided model 'ListModel', not a custom one from C++ (look at further example)!
// this is QML-based standard QML Model (ListModel), not one coming from C++!
ListModel {
    // data "rows" of the model (like in RDBMS and qt C++ terminology)
    ListElement {
        name: "Bill"
        email: "bill5@gmail.com"
    }

    ListElement {
        name: "John"
        email: "john1@gmail.com"
    }

    ListElement {
        name: "Sam"
        email: "sam@gmail.com"
    }
}
