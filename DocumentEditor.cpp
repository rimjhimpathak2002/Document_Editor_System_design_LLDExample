#include<iostream>
#include<vector>
#include<string>
#include<fstream>
using namespace std;

//Abstraction for document elements
class DocumentElement{
    public: 
        virtual string render() = 0; 
        // This line creates an abstract class where every child class must implement its own render() function.
        //=0 means it is a pure virtual function.
        // You are forcing sub classes to implement this render function compulsorily.
        //Sabka render() alag hoga, but aap chahte ho ki sab ke paas render() function must exist.
};

//Concrete implementation for text elements
class TextElement : public DocumentElement
{
    private: 
        string text;
    
    public: 
        TextElement(string text)
        {
            this->text = text;
        }

        string render() override 
        {
            return text; 
        }
};

class ImageElement : public DocumentElement{
    private: 
         string imagePath; 
    public:
         ImageElement(string imagePath)
         {
            this->imagePath = imagePath;
         }

         string render() override 
         {
            return "[Image: " + imagePath + "]";
         }
};

class NewLineElement : public DocumentElement 
{
    public: 
        string render() override 
        {
            return "\n";
        }
};

class TabSpaceElement : public DocumentElement{
    public: 
        string render() override 
        {
            return "\t";
        }
};

//Document class responsible for holding a collection of elements
class Document 
{
   private: 
      vector<DocumentElement*> documentElements;

   public: 
      void addElement(DocumentElement* element)
      {
        documentElements.push_back(element);
      }

      //Renders the document by concatenating the render output of all elements. 
      string render(){
        string result;
         for(auto element : documentElements)
         {
            //Every element has its own render method.
            result+=element->render();
         }
         return result;
      }
};

//Persistence Interface 
class Persistence 
{
    public: 
       virtual void save(string data) = 0;
};

//Filestorage implementation of Persistance 
class FileStorage : public Persistence 
{
    public: 
       void save(string data) override 
       {
           ofstream outFile("document.txt");
           if(outFile)
           {
               outFile << data; 
               outFile.close();
               cout<<"Document saved to document.txt"<<endl;
           }
           else 
           {
             cout<<"Error: unable to open file for writing."<<endl;
           }
       }
};

//Placeholder DBStorage implementation 
class DBStorage : public Persistence 
{
    public: 
       void save(string data) override 
       {
         //Save to DB
       }
};

//DocumentEditor class managing client interactions 
class DocumentEditor 
{
   private: 
      Document* document; 
      Persistence* storage; 
      string renderedDocument; 

   public: 
      DocumentEditor(Document* document, Persistence* storage)
      {
        this->document = document;
        this->storage = storage;
      }
      void addText(string text)
      {
        document->addElement(new TextElement(text));
      }
      void addImage(string imagePath)
      {
        document->addElement(new ImageElement(imagePath));
      }
      void addNewLine()
      {
        document->addElement(new NewLineElement());
      }
      void addTabSpace()
      {
        document->addElement(new TabSpaceElement());
      }
      string renderDocument()
      {
        if(renderedDocument.empty())
        {
            renderedDocument = document->render();
        }
        return renderedDocument;
      }
      void saveDocument()
      {
        storage->save(renderDocument());
      }
};
int main()
{
    Document* document = new Document(); 
    Persistence* persistence = new FileStorage();
    DocumentEditor* editor = new DocumentEditor(document, persistence);

    //Simulate a client using the editor with common text formatting features. 
    editor->addText("hello, world!");
    editor->addNewLine();
    editor->addText("This is a real-worl document editor example.");
    editor->addNewLine();
    editor->addTabSpace();
    editor->addText("indented text after a tab space");
    editor->addNewLine();
    editor->addImage("picture.jpg");

    //Render and display the final document.
    cout<<editor->renderDocument()<<endl;
    editor->saveDocument();
    return 0;
}