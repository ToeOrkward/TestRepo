#include <gtk/gtk.h>
#include <glade/glade.h>
#include <string.h>
#include <stdlib.h>
#include "membre.h"

#define FILENAME "membres.txt"

static GtkWidget *window1;
static GtkWidget *addMemberA;
static GtkWidget *entry_cin, *entry_firstname, *entry_lastname, *entry_dateofbirth;
static GtkWidget *radio_male, *radio_female;
static GtkWidget *entry_phonenumber, *entry_emailaddress, *entry_address;
static GtkWidget *combobox_membershiptype, *entry_startdate, *entry_enddate;
static GtkWidget *combobox_paymentmethod, *entry_amountpaid, *combobox_paymentstatus;
static GtkWidget *entry_username, *entry_password, *entry_confirmpassword;
static GtkWidget *entryAlSup;      
static GtkWidget *entryAlupdate;   
static int current_edit_cin = -1;  
static int is_edit_mode = 0;       
static void clear_add_form(void)
{
    if (GTK_IS_ENTRY(entry_cin)) gtk_entry_set_text(GTK_ENTRY(entry_cin), "");
    if (GTK_IS_ENTRY(entry_firstname)) gtk_entry_set_text(GTK_ENTRY(entry_firstname), "");
    if (GTK_IS_ENTRY(entry_lastname)) gtk_entry_set_text(GTK_ENTRY(entry_lastname), "");
    if (GTK_IS_ENTRY(entry_dateofbirth)) gtk_entry_set_text(GTK_ENTRY(entry_dateofbirth), "");
    if (GTK_IS_TOGGLE_BUTTON(radio_male)) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_male), TRUE);
    if (GTK_IS_ENTRY(entry_phonenumber)) gtk_entry_set_text(GTK_ENTRY(entry_phonenumber), "");
    if (GTK_IS_ENTRY(entry_emailaddress)) gtk_entry_set_text(GTK_ENTRY(entry_emailaddress), "");
    if (GTK_IS_ENTRY(entry_address)) gtk_entry_set_text(GTK_ENTRY(entry_address), "");
    if (GTK_IS_ENTRY(entry_startdate)) gtk_entry_set_text(GTK_ENTRY(entry_startdate), "");
    if (GTK_IS_ENTRY(entry_enddate)) gtk_entry_set_text(GTK_ENTRY(entry_enddate), "");
    if (GTK_IS_ENTRY(entry_amountpaid)) gtk_entry_set_text(GTK_ENTRY(entry_amountpaid), "");
    if (GTK_IS_ENTRY(entry_username)) gtk_entry_set_text(GTK_ENTRY(entry_username), "");
    if (GTK_IS_ENTRY(entry_password)) gtk_entry_set_text(GTK_ENTRY(entry_password), "");
    if (GTK_IS_ENTRY(entry_confirmpassword)) gtk_entry_set_text(GTK_ENTRY(entry_confirmpassword), "");
    
    is_edit_mode = 0;
    current_edit_cin = -1;
}

static void fill_form_with_member(const membre *m)
{
    if (!m) return;
    
    char cin_str[20];
    sprintf(cin_str, "%d", m->cin);
    
    if (GTK_IS_ENTRY(entry_cin)) gtk_entry_set_text(GTK_ENTRY(entry_cin), cin_str);
    if (GTK_IS_ENTRY(entry_firstname)) gtk_entry_set_text(GTK_ENTRY(entry_firstname), m->firstname);
    if (GTK_IS_ENTRY(entry_lastname)) gtk_entry_set_text(GTK_ENTRY(entry_lastname), m->lastname);
    if (GTK_IS_ENTRY(entry_dateofbirth)) gtk_entry_set_text(GTK_ENTRY(entry_dateofbirth), m->dateofbirth);
 
    if (GTK_IS_TOGGLE_BUTTON(radio_male) && GTK_IS_TOGGLE_BUTTON(radio_female)) {
        if (strcmp(m->gender, "Male") == 0) {
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_male), TRUE);
        } else if (strcmp(m->gender, "Female") == 0) {
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_female), TRUE);
        }
    }
    
    if (GTK_IS_ENTRY(entry_phonenumber)) gtk_entry_set_text(GTK_ENTRY(entry_phonenumber), m->phonenumber);
    if (GTK_IS_ENTRY(entry_emailaddress)) gtk_entry_set_text(GTK_ENTRY(entry_emailaddress), m->emailaddress);
    if (GTK_IS_ENTRY(entry_address)) gtk_entry_set_text(GTK_ENTRY(entry_address), m->address);
    if (GTK_IS_ENTRY(entry_startdate)) gtk_entry_set_text(GTK_ENTRY(entry_startdate), m->subscriptionstartdate);
    if (GTK_IS_ENTRY(entry_enddate)) gtk_entry_set_text(GTK_ENTRY(entry_enddate), m->subscriptionenddate);
    
    char amount_str[20];
    sprintf(amount_str, "%.2f", m->amountpaid);
    if (GTK_IS_ENTRY(entry_amountpaid)) gtk_entry_set_text(GTK_ENTRY(entry_amountpaid), amount_str);
    
    if (GTK_IS_ENTRY(entry_username)) gtk_entry_set_text(GTK_ENTRY(entry_username), m->username);
    if (GTK_IS_ENTRY(entry_password)) gtk_entry_set_text(GTK_ENTRY(entry_password), m->password);
    if (GTK_IS_ENTRY(entry_confirmpassword)) gtk_entry_set_text(GTK_ENTRY(entry_confirmpassword), m->confirmpassword);
}

static const char* safe_get_entry_text(GtkWidget *entry)
{
    if (entry && GTK_IS_ENTRY(entry)) {
        return gtk_entry_get_text(GTK_ENTRY(entry));
    }
    return "";
}
static const char* safe_get_combo_text(GtkWidget *combo)
{
    if (combo && GTK_IS_COMBO_BOX(combo)) {
        return gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo));
    }
    return "";
}
void on_save_clicked(GtkButton *button, gpointer user_data)
{
    (void)button;
    (void)user_data;
    
    membre m;
    const char *temp;
    temp = safe_get_entry_text(entry_cin);
    m.cin = atoi(temp);
    temp = safe_get_entry_text(entry_firstname);
    strcpy(m.firstname, temp);
    temp = safe_get_entry_text(entry_lastname);
    strcpy(m.lastname, temp);
    temp = safe_get_entry_text(entry_dateofbirth);
    strcpy(m.dateofbirth, temp);
    if (radio_male && GTK_IS_TOGGLE_BUTTON(radio_male) && 
        gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_male))) {
        strcpy(m.gender, "Male");
    } else if (radio_female && GTK_IS_TOGGLE_BUTTON(radio_female) && 
               gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_female))) {
        strcpy(m.gender, "Female");
    } else {
        strcpy(m.gender, "Unknown");
    }
    temp = safe_get_entry_text(entry_phonenumber);
    strcpy(m.phonenumber, temp);
    temp = safe_get_entry_text(entry_emailaddress);
    strcpy(m.emailaddress, temp);
    temp = safe_get_entry_text(entry_address);
    strcpy(m.address, temp);
    temp = safe_get_combo_text(combobox_membershiptype);
    strcpy(m.membershiptype, temp);
    temp = safe_get_entry_text(entry_startdate);
    strcpy(m.subscriptionstartdate, temp);
    temp = safe_get_entry_text(entry_enddate);
    strcpy(m.subscriptionenddate, temp);
    temp = safe_get_combo_text(combobox_paymentmethod);
    strcpy(m.paymentmethod, temp);
    temp = safe_get_entry_text(entry_amountpaid);
    m.amountpaid = atof(temp);
    temp = safe_get_combo_text(combobox_paymentstatus);
    strcpy(m.paymentstatus, temp);
    temp = safe_get_entry_text(entry_username);
    strcpy(m.username, temp);
    temp = safe_get_entry_text(entry_password);
    strcpy(m.password, temp);
    temp = safe_get_entry_text(entry_confirmpassword);
    strcpy(m.confirmpassword, temp);

    if (ajouter_membre(FILENAME, m)) {
        g_print("member added successfully\n");
    } else {
        g_print("not saved\n");
    }

    clear_add_form();
}
void on_modify_clicked(GtkButton *button, gpointer user_data)
{
    (void)button;
    (void)user_data;
    
    if (!is_edit_mode || current_edit_cin == -1) {
        g_print("not in edit mode! Please use the modifier button from main window first.\n");
        return;
    }
    
    membre m;
    const char *temp;
    m.cin = current_edit_cin;
    temp = safe_get_entry_text(entry_firstname);
    strcpy(m.firstname, temp);
    temp = safe_get_entry_text(entry_lastname);
    strcpy(m.lastname, temp);
    temp = safe_get_entry_text(entry_dateofbirth);
    strcpy(m.dateofbirth, temp);
    if (radio_male && GTK_IS_TOGGLE_BUTTON(radio_male) && 
        gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_male))) {
        strcpy(m.gender, "Male");
    } else if (radio_female && GTK_IS_TOGGLE_BUTTON(radio_female) && 
               gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_female))) {
        strcpy(m.gender, "Female");
    } else {
        strcpy(m.gender, "Unknown");
    }
    temp = safe_get_entry_text(entry_phonenumber);
    strcpy(m.phonenumber, temp);
    temp = safe_get_entry_text(entry_emailaddress);
    strcpy(m.emailaddress, temp);
    temp = safe_get_entry_text(entry_address);
    strcpy(m.address, temp);
    temp = safe_get_combo_text(combobox_membershiptype);
    strcpy(m.membershiptype, temp);
    temp = safe_get_entry_text(entry_startdate);
    strcpy(m.subscriptionstartdate, temp);
    temp = safe_get_entry_text(entry_enddate);
    strcpy(m.subscriptionenddate, temp);
    temp = safe_get_combo_text(combobox_paymentmethod);
    strcpy(m.paymentmethod, temp);
    temp = safe_get_entry_text(entry_amountpaid);
    m.amountpaid = atof(temp);
    temp = safe_get_combo_text(combobox_paymentstatus);
    strcpy(m.paymentstatus, temp);
    temp = safe_get_entry_text(entry_username);
    strcpy(m.username, temp);
    temp = safe_get_entry_text(entry_password);
    strcpy(m.password, temp);
    temp = safe_get_entry_text(entry_confirmpassword);
    strcpy(m.confirmpassword, temp);
    if (modifier_membre(FILENAME, current_edit_cin, m)) {
        g_print("Member with CIN %d updated successfully!\n", current_edit_cin);
    } else {
        g_print("Error updating member!\n");
    }

    clear_add_form();
}
void on_clear_clicked(GtkButton *button, gpointer user_data)
{
    (void)button;
    (void)user_data;
    clear_add_form();
}
void on_supprimer_clicked(GtkButton *button, gpointer user_data)
{
    (void)button;
    (void)user_data;
    
    if (entryAlSup && GTK_IS_ENTRY(entryAlSup)) {
        const char *cin_text = gtk_entry_get_text(GTK_ENTRY(entryAlSup));
        int cin = atoi(cin_text);
        
        if (cin > 0) {
            if (supprimer_membre(FILENAME, cin)) {
                g_print("member with CIN %d deleted successfully!\n", cin);
                gtk_entry_set_text(GTK_ENTRY(entryAlSup), "");
            } else {
                g_print("error with deliting\n", cin);
            }
        } else {
            g_print("error del");
        }
    }
}

void on_modifier_clicked(GtkButton *button, gpointer user_data)
{
    (void)button;
    (void)user_data;
    
    if (entryAlupdate && GTK_IS_ENTRY(entryAlupdate)) {
        const char *cin_text = gtk_entry_get_text(GTK_ENTRY(entryAlupdate));
        int cin = atoi(cin_text);
        
        if (cin > 0) {
            membre m = chercher_membre(FILENAME, cin);
            
            if (m.cin != -1) {
                is_edit_mode = 1;
                current_edit_cin = cin;
                
                if (window1) {
                    gtk_widget_hide(window1);
                }
                
                if (addMemberA) {
                    fill_form_with_member(&m);
                    gtk_widget_show(addMemberA);
                }
                
                gtk_entry_set_text(GTK_ENTRY(entryAlupdate), "");
            } else {
                g_print("Member with CIN %d not found!\n", cin);
            }
        } else {
            g_print("please enter a valid CIN number!\n");
        }
    }
}
void on_return_clicked(GtkButton *button, gpointer user_data)
{
    (void)button;
    (void)user_data;
    
    if (addMemberA) {
        gtk_widget_hide(addMemberA);
    }
    
    if (window1) {
        gtk_widget_show(window1);
    }
    
    clear_add_form();
}
void on_ajouter_clicked(GtkButton *button, gpointer user_data)
{
    (void)button;
    (void)user_data;
    
    is_edit_mode = 0;
    current_edit_cin = -1;
    
    if (window1) {
        gtk_widget_hide(window1);
    }
    
    if (addMemberA) {
        clear_add_form();
        gtk_widget_show(addMemberA);
    }
}
static void initialize_windows(GladeXML *xml)
{
    GList *widgets = glade_xml_get_widget_prefix(xml, "");
    GList *iter;
    
    for (iter = widgets; iter != NULL; iter = iter->next) {
        GtkWidget *widget = GTK_WIDGET(iter->data);
        if (GTK_IS_WINDOW(widget)) {
            gtk_widget_hide(widget);
        }
    }
    
    g_list_free(widgets);
}
static void bind_widgets(GladeXML *xml)
{
    window1 = glade_xml_get_widget(xml, "window1");
    if (!window1) {
        return;
    }
    addMemberA = glade_xml_get_widget(xml, "addMemberA");
    entryAlSup = glade_xml_get_widget(xml, "entryAlSup");
    entryAlupdate = glade_xml_get_widget(xml, "entryAlupdate");
    entry_cin = glade_xml_get_widget(xml, "cin");
    entry_firstname = glade_xml_get_widget(xml, "firstname");
    entry_lastname = glade_xml_get_widget(xml, "lastname");
    entry_dateofbirth = glade_xml_get_widget(xml, "dateofbirth");
    radio_male = glade_xml_get_widget(xml, "male");
    radio_female = glade_xml_get_widget(xml, "female");
    entry_phonenumber = glade_xml_get_widget(xml, "phonenumber");
    entry_emailaddress = glade_xml_get_widget(xml, "emailaddress");
    entry_address = glade_xml_get_widget(xml, "address");
    combobox_membershiptype = glade_xml_get_widget(xml, "membershiptype");
    entry_startdate = glade_xml_get_widget(xml, "startdate");
    entry_enddate = glade_xml_get_widget(xml, "enddate");
    combobox_paymentmethod = glade_xml_get_widget(xml, "paymentmethod");
    entry_amountpaid = glade_xml_get_widget(xml, "amountpaid");
    combobox_paymentstatus = glade_xml_get_widget(xml, "paymentstatus");
    entry_username = glade_xml_get_widget(xml, "username");
    entry_password = glade_xml_get_widget(xml, "password");
    entry_confirmpassword = glade_xml_get_widget(xml, "confirmpassword");

    GtkWidget *btn_save = glade_xml_get_widget(xml, "save");
    if (btn_save && GTK_IS_BUTTON(btn_save)) {
        g_signal_connect(btn_save, "clicked", G_CALLBACK(on_save_clicked), NULL);
    }

    GtkWidget *btn_modify = glade_xml_get_widget(xml, "modify");
    if (btn_modify && GTK_IS_BUTTON(btn_modify)) {
        g_signal_connect(btn_modify, "clicked", G_CALLBACK(on_modify_clicked), NULL);
    }

    GtkWidget *btn_clear = glade_xml_get_widget(xml, "clear");
    if (btn_clear && GTK_IS_BUTTON(btn_clear)) {
        g_signal_connect(btn_clear, "clicked", G_CALLBACK(on_clear_clicked), NULL);
    }

    GtkWidget *btn_return = glade_xml_get_widget(xml, "return");
    if (btn_return && GTK_IS_BUTTON(btn_return)) {
        g_signal_connect(btn_return, "clicked", G_CALLBACK(on_return_clicked), NULL);
    }

    GtkWidget *btn_ajouter = glade_xml_get_widget(xml, "ajouter");
    if (btn_ajouter && GTK_IS_BUTTON(btn_ajouter)) {
        g_signal_connect(btn_ajouter, "clicked", G_CALLBACK(on_ajouter_clicked), NULL);
    }

    GtkWidget *btn_supprimer = glade_xml_get_widget(xml, "supprimer");
    if (btn_supprimer && GTK_IS_BUTTON(btn_supprimer)) {
        g_signal_connect(btn_supprimer, "clicked", G_CALLBACK(on_supprimer_clicked), NULL);
    }

    GtkWidget *btn_modifier = glade_xml_get_widget(xml, "modifier");
    if (btn_modifier && GTK_IS_BUTTON(btn_modifier)) {
        g_signal_connect(btn_modifier, "clicked", G_CALLBACK(on_modifier_clicked), NULL);
    }

    g_signal_connect(window1, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(addMemberA, "destroy", G_CALLBACK(gtk_main_quit), NULL);
}
int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);

    GladeXML *xml = glade_xml_new("projectc.glade", NULL, NULL);
    if (!xml) {
        g_error("failed to load 'projectc.glade'");
        return 1;
    }

    bind_widgets(xml);
    initialize_windows(xml);

    if (window1) {
        gtk_widget_show(window1);
    } else {
        g_error("window not found");
        return 1;
    }
    gtk_main();
    return 0;
}
